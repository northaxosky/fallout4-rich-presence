#include "pch.h"

#include "Presence/FormatTemplate.h"
#include "Presence/Utf8Text.h"

#include <algorithm>
#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	using namespace Presence::Utf8Text;

	[[nodiscard]] std::string_view ResolveToken(Presence::FormatToken a_token, const Presence::FormatValues& a_values) noexcept
	{
		switch (a_token)
		{
			case Presence::FormatToken::kName:
				return a_values.name;
			case Presence::FormatToken::kLevel:
				return a_values.level;
			case Presence::FormatToken::kQuest:
				return a_values.quest;
			case Presence::FormatToken::kObjective:
				return a_values.objective;
			case Presence::FormatToken::kLocation:
				return a_values.location;
			case Presence::FormatToken::kWorldspace:
				return a_values.worldspace;
			case Presence::FormatToken::kState:
				return a_values.state;
			case Presence::FormatToken::kTarget:
				return a_values.target;
			case Presence::FormatToken::kActivity:
				return a_values.activity;
		}

		return {};
	}

}

namespace Presence
{
	std::optional<FormatToken> FindFormatToken(std::string_view a_name) noexcept
	{
		if (a_name == "name")
		{
			return FormatToken::kName;
		}
		if (a_name == "level")
		{
			return FormatToken::kLevel;
		}
		if (a_name == "quest")
		{
			return FormatToken::kQuest;
		}
		if (a_name == "objective")
		{
			return FormatToken::kObjective;
		}
		if (a_name == "location")
		{
			return FormatToken::kLocation;
		}
		if (a_name == "worldspace")
		{
			return FormatToken::kWorldspace;
		}
		if (a_name == "state")
		{
			return FormatToken::kState;
		}
		if (a_name == "target")
		{
			return FormatToken::kTarget;
		}
		if (a_name == "activity")
		{
			return FormatToken::kActivity;
		}

		return std::nullopt;
	}

	FormatTemplate::FormatTemplate(std::vector<Segment> a_segments, bool a_hasTokens) :
		segments_(std::move(a_segments)),
		hasTokens_(a_hasTokens)
	{}

	std::expected<FormatTemplate, FormatTemplateError> FormatTemplate::Compile(std::string_view a_source)
	{
		if (a_source.size() > kFormatTemplateSourceLimit)
		{
			return std::unexpected(FormatTemplateError{
				.position = kFormatTemplateSourceLimit,
				.message = "template exceeds 512 bytes" });
		}

		std::vector<Segment> segments;
		std::size_t          literalStart = 0;
		std::size_t          position = 0;
		bool                 hasTokens = false;

		const auto addLiteral = [&segments](std::string_view a_literal) {
			const auto metrics = MeasureSeparators(a_literal);
			segments.push_back(Segment{
				.kind = SegmentKind::kLiteral,
				.literal = std::string{ a_literal },
				.token = FormatToken::kName,
				.separatorPrefixLength = metrics.prefixLength,
				.separatorSuffixLength = metrics.suffixLength,
				.prefixHasPunctuation = metrics.prefixHasPunctuation,
				.suffixHasPunctuation = metrics.suffixHasPunctuation });
		};

		while (position < a_source.size())
		{
			if (a_source[position] == '}')
			{
				return std::unexpected(FormatTemplateError{
					.position = position,
					.message = "unmatched closing brace" });
			}

			if (a_source[position] != '{')
			{
				++position;
				continue;
			}

			if (position > literalStart)
			{
				addLiteral(a_source.substr(literalStart, position - literalStart));
			}

			const auto closingBrace = a_source.find('}', position + 1);
			if (closingBrace == std::string_view::npos)
			{
				return std::unexpected(FormatTemplateError{
					.position = position,
					.message = "unmatched opening brace" });
			}

			const auto tokenText = a_source.substr(position + 1, closingBrace - position - 1);
			if (tokenText.contains('{'))
			{
				return std::unexpected(FormatTemplateError{
					.position = position,
					.message = "nested opening brace" });
			}

			const auto token = FindFormatToken(tokenText);
			if (!token)
			{
				return std::unexpected(FormatTemplateError{
					.position = position,
					.message = "unknown token {" + std::string{ tokenText } + "}" });
			}
			segments.push_back(Segment{
				.kind = SegmentKind::kToken,
				.literal = {},
				.token = *token,
				.separatorPrefixLength = 0,
				.separatorSuffixLength = 0,
				.prefixHasPunctuation = false,
				.suffixHasPunctuation = false });
			hasTokens = true;

			position = closingBrace + 1;
			literalStart = position;
		}

		if (literalStart < a_source.size())
		{
			addLiteral(a_source.substr(literalStart));
		}

		return FormatTemplate{ std::move(segments), hasTokens };
	}

	std::string FormatTemplate::Render(const FormatValues& a_values) const
	{
		if (hasTokens_)
		{
			const auto hasResolvedToken = std::ranges::any_of(segments_, [&a_values](const auto& a_segment) {
				return a_segment.kind == SegmentKind::kToken && !ResolveToken(a_segment.token, a_values).empty();
			});
			if (!hasResolvedToken)
			{
				return {};
			}
		}

		std::size_t capacity = 0;
		for (const auto& segment : segments_)
		{
			capacity += segment.kind == SegmentKind::kLiteral ? segment.literal.size() : ResolveToken(segment.token, a_values).size();
		}

		std::string      output;
		std::string_view boundary;
		std::string_view lastLiteralSuffix;
		std::size_t      lastLiteralSuffixLength = 0;
		bool             boundaryHasPunctuation = false;
		bool             lastSuffixHasPunctuation = false;
		bool             pendingSeam = false;
		bool             lastWasLiteral = false;
		output.reserve(capacity);

		const auto mergeBoundary = [&boundary, &boundaryHasPunctuation](std::string_view a_candidate, bool a_hasPunctuation) {
			if (!a_candidate.empty() &&
				(boundary.empty() || (!boundaryHasPunctuation && a_hasPunctuation)))
			{
				boundary = a_candidate;
				boundaryHasPunctuation = a_hasPunctuation;
			}
		};
		const auto emitBoundary = [&output, &boundary, &boundaryHasPunctuation, &pendingSeam]() {
			if (!output.empty() && !boundary.empty())
			{
				output += boundary;
			}
			boundary = {};
			boundaryHasPunctuation = false;
			pendingSeam = false;
		};

		for (const auto& segment : segments_)
		{
			if (segment.kind == SegmentKind::kToken)
			{
				const auto value = ResolveToken(segment.token, a_values);
				if (value.empty())
				{
					if (lastWasLiteral && lastLiteralSuffixLength != 0)
					{
						output.resize(output.size() - lastLiteralSuffixLength);
						mergeBoundary(lastLiteralSuffix, lastSuffixHasPunctuation);
					}
					pendingSeam = true;
				}
				else
				{
					if (pendingSeam)
					{
						emitBoundary();
					}
					output += value;
				}

				lastLiteralSuffix = {};
				lastLiteralSuffixLength = 0;
				lastSuffixHasPunctuation = false;
				lastWasLiteral = false;
				continue;
			}

			auto literal = std::string_view{ segment.literal };
			if (pendingSeam)
			{
				mergeBoundary(literal.substr(0, segment.separatorPrefixLength), segment.prefixHasPunctuation);
				literal.remove_prefix(segment.separatorPrefixLength);
			}

			if (!literal.empty())
			{
				if (pendingSeam)
				{
					emitBoundary();
				}
				output += literal;
			}

			lastLiteralSuffixLength = std::min(segment.separatorSuffixLength, literal.size());
			lastLiteralSuffix = literal.substr(literal.size() - lastLiteralSuffixLength);
			lastSuffixHasPunctuation = segment.suffixHasPunctuation;
			lastWasLiteral = !literal.empty();
		}

		CollapseWhitespace(output);
		return output;
	}
}
