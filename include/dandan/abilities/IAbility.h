#ifndef IABILITY_H
#define IABILITY_H

#include "dandan/abilities/AbilityContext.h"
#include "dandan/core/ExecutionContext.h"
#include "dandan/effects/one_shot/IOneShotEffect.h"
#include <memory>

namespace dandan::core
{
    class Game;
} // namespace dandan::core

namespace dandan::events
{
    class IEvent;
}

namespace dandan::abilities
{
    /** @brief The interface for all abilities.
     *
     *It defines the definition of an
     * ability, all cards instead hold BoundAbilities that are attached to a
     * specific card and player, but the definition of the ability is shared
     * between all instances of that ability.
     *
     * @class IAbility
     */
    class IAbility
    {
    public:
        IAbility() = default;
        IAbility(const IAbility &) = delete;
        IAbility(IAbility &&) = delete;
        IAbility &operator=(const IAbility &) = delete;
        IAbility &operator=(IAbility &&) = delete;
        virtual ~IAbility() = default;

        /** @brief Get the display string for the ability
         * @return The display string
         */
        [[nodiscard]] virtual std::string display() const;

        /** @brief Get the display string for a specific option of the ability
         * @param index The index of the option
         * @return The display string for the option
         */
        [[nodiscard]] virtual std::string displayOption(
            [[maybe_unused]] size_t index) const
        {
            return {};
        }

        /** Create the effect for the ability
         * @param exec_ctx The execution context to mutate when the ability is
         * resolving
         * @param context The context for the ability's execution
         * @return The effect created by the ability
         */
        [[nodiscard]] virtual std::unique_ptr<effects::IOneShotEffect>
        createEffect(core::ExecutionContext exec_ctx,
                     AbilityContext context) const = 0;

        /** Create a copy of the ability.
         * @return The copy of the ability
         */
        [[nodiscard]] virtual std::unique_ptr<IAbility> clone() const = 0;
    };
}; // namespace dandan::abilities

#endif
