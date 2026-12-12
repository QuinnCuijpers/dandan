#ifndef DANDAN_BASICLANDABILITY_H
#define DANDAN_BASICLANDABILITY_H

#include "dandan/abilities/AbilityContext.h"
#include "dandan/abilities/IAbility.h"
#include "dandan/abilities/IActivatableAbility.h"
#include "dandan/abilities/ManaAbility.h"
#include "dandan/core/ExecutionContext.h"
#include <memory>
#include <unordered_map>

namespace dandan::abilities
{

    /** @brief An ability that represents a basic land's ability to produce
     * mana.
     * @class BasicLandAbility
     *
     * @implements IAbility
     * @implements IActivatableAbility
     */
    class BasicLandAbility final : public IAbility, public IActivatableAbility
    {
    public:
        BasicLandAbility();

        [[nodiscard]] std::string display() const override;

        [[nodiscard]] std::string displayOption(
            [[maybe_unused]] size_t index) const override;

        bool resolvesImmediately() const override
        {
            return true;
        }

        [[nodiscard]] bool canActivate(
            [[maybe_unused]] core::ExecutionContext exec_ctx,
            [[maybe_unused]] const AbilityContext &context) const override;

        std::unique_ptr<effects::IOneShotEffect> activate(
            core::ExecutionContext exec_ctx,
            AbilityContext context) const override
        {
            return createEffect(exec_ctx, context);
        }

        /** @brief Get the number of options for the ability
         * @return The number of options
         */
        [[nodiscard]] size_t optionsAmount() const override;

        std::unique_ptr<effects::IOneShotEffect> createEffect(
            core::ExecutionContext exec_ctx,
            AbilityContext context) const override;

        /**
         * @brief Get the underlying mana ability
         * @param exec_ctx The execution context in which to get the mana
         * ability
         * @param context The ability context
         * @return The mana ability
         */
        const ManaAbility *getManaAbility(core::ExecutionContext exec_ctx,
                                          const AbilityContext &context) const;

        [[nodiscard]] std::unique_ptr<IAbility> clone() const override;

    private:
        const std::unordered_map<core::SubType, std::unique_ptr<ManaAbility>>
            m_basic_land_ability_map;
    };
} // namespace dandan::abilities

#endif
