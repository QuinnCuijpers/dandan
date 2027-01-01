
#include "dandan/core/CardCharacteristics.h"
#include <algorithm>

namespace dandan::core
{

    CardCharacteristics::CardCharacteristics(
        ColorWord color, std::vector<SubType> subtypes, Stats base_stats,
        bool loses_all_abilities,
        std::vector<std::unique_ptr<abilities::IAbility>> additional_abilities)
        : color(color), subtypes(std::move(subtypes)), base_stats(base_stats),
          loses_all_abilities(loses_all_abilities),
          additional_abilities(std::move(additional_abilities))
    {
    }

    CardCharacteristics::CardCharacteristics(const CardCharacteristics &other)
        : color(other.color), subtypes(other.subtypes),
          base_stats(other.base_stats),
          loses_all_abilities(other.loses_all_abilities)
    {

        std::transform(other.additional_abilities.begin(),
                       other.additional_abilities.end(),
                       std::back_inserter(additional_abilities),
                       [](const auto &ability) { return ability->clone(); });
    }

    CardCharacteristics &CardCharacteristics::operator=(
        const CardCharacteristics &other)
    {
        if (this != &other)
        {
            color = other.color;
            subtypes = other.subtypes;
            base_stats = other.base_stats;
            loses_all_abilities = other.loses_all_abilities;
            additional_abilities.clear();

            std::transform(other.additional_abilities.begin(),
                           other.additional_abilities.end(),
                           std::back_inserter(additional_abilities),
                           [](const auto &ability)
                           { return ability->clone(); });
        }
        return *this;
    }
} // namespace dandan::core
