#ifndef DANDAN_IACTIVATABLEABILITY_H
#define DANDAN_IACTIVATABLEABILITY_H

#include "dandan/abilities/AbilityContext.h"
#include "dandan/core/ExecutionContext.h"
#include "dandan/effects/one_shot/IOneShotEffect.h"

namespace dandan::abilities
{
    /** @brief Capability interface for abilities that a player can activate.
     * @class IActivatableAbility
     *
     */
    class IActivatableAbility
    {
    public:
        IActivatableAbility() = default;
        IActivatableAbility(const IActivatableAbility &) = default;
        IActivatableAbility(IActivatableAbility &&) = delete;
        IActivatableAbility &operator=(const IActivatableAbility &) = default;
        IActivatableAbility &operator=(IActivatableAbility &&) = delete;
        virtual ~IActivatableAbility() = default;

        /** @brief Whether the ability resolves without using the stack.
         * @return True if activation resolves immediately, false otherwise.
         */
        [[nodiscard]] virtual bool resolvesImmediately() const
        {
            return false;
        }

        /** @brief Activate the ability and produce its effect.
         * @param exec_ctx The execution context.
         * @param context The context for the ability's execution.
         * @return An effect to resolve immediately, or nullptr otherwise.
         */
        [[nodiscard]] virtual std::unique_ptr<effects::IOneShotEffect> activate(
            core::ExecutionContext exec_ctx, AbilityContext context) const = 0;

        /** @brief Determine if the ability can be activated.
         * @param exec_ctx The execution context to check for activation
         * conditions.
         * @param context The context for the ability's execution.
         * @return True if the ability can be activated, false otherwise.
         */
        [[nodiscard]] virtual bool canActivate(
            [[maybe_unused]] core::ExecutionContext exec_ctx,
            [[maybe_unused]] const AbilityContext &context) const = 0;

        /** @brief Get the number of options for the ability
         * @return The number of options
         */
        [[nodiscard]] virtual size_t optionsAmount() const
        {
            return 1;
        }
    };
} // namespace dandan::abilities
#endif // !
