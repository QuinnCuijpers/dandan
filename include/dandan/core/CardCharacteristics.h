#ifndef DANDAN_CARDCHARACTERISTIC_H
#define DANDAN_CARDCHARACTERISTIC_H
#include "dandan/abilities/IAbility.h"
#include "dandan/core/CardTypes.h"
#include "dandan/core/ColorWord.h"
#include "dandan/core/Stats.h"
#include <memory>
#include <vector>

namespace dandan::core
{

    /** @brief The mutable characteristics of a card instance.
     *
     * These values can be changed by continuous effects and are kept separate
     * from the static CardData shared by every instance of the same card.
     * @struct CardCharacteristics
     */
    struct CardCharacteristics
    {
        /// The current color of the card.
        ColorWord color{ColorWord::Colorless};
        /// The current subtypes of the card. A vector is used instead of a set
        /// because JSON serialization requires stable ordering.
        std::vector<SubType> subtypes;
        /// The current base power and toughness of the card.
        Stats base_stats{};
        /// Whether the card currently loses all of its abilities.
        bool loses_all_abilities{};
        /// Abilities granted to the card in addition to its printed abilities.
        std::vector<std::unique_ptr<abilities::IAbility>> additional_abilities;

        CardCharacteristics() = default;
        ~CardCharacteristics() = default;

        /** Constructs a full set of card characteristics.
         * @param color The current color of the card.
         * @param subtypes The current subtypes of the card.
         * @param base_stats The current base power and toughness.
         * @param loses_all_abilities Whether the card loses all abilities.
         * @param additional_abilities Abilities granted to the card.
         */
        CardCharacteristics(ColorWord color, std::vector<SubType> subtypes,
                            Stats base_stats, bool loses_all_abilities,
                            std::vector<std::unique_ptr<abilities::IAbility>>
                                additional_abilities);
        /** Copies characteristics, including the additional abilities.
         * @param other The characteristics to copy.
         */
        CardCharacteristics(const CardCharacteristics &other);

        /** Copies characteristics, including the additional abilities.
         * @param other The characteristics to copy.
         * @return A reference to this object.
         */
        CardCharacteristics &operator=(const CardCharacteristics &other);

        /** Moves characteristics from another object. */
        CardCharacteristics(CardCharacteristics &&) noexcept = default;
        /** Moves characteristics from another object.
         * @return A reference to this object.
         */
        CardCharacteristics &operator=(CardCharacteristics &&) noexcept =
            default;
    };

} // namespace dandan::core
#endif
