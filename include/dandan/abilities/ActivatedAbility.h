#ifndef DANDAN_ACTIVATED_ABILITY_H
#define DANDAN_ACTIVATED_ABILITY_H

#include "IAbility.h"
#include "dandan/abilities/IActivatableAbility.h"
#include "dandan/core/ExecutionContext.h"
#include "dandan/costs/ICost.h"
#include "dandan/effects/one_shot/IOneShotEffect.h"
#include <memory>

namespace dandan::core
{
    class Game;
}

namespace dandan::abilities
{
    /** @brief An activated ability is any ability that can be activated by a
     * player at instant speed. It consists of a cost that must be paid to
     * activate the ability and an effect that is applied when the ability
     * resolves.
     * @class ActivatedAbility
     *
     * @implements IAbility
     * @implements IActivatableAbility
     */
    class ActivatedAbility final : public IAbility, public IActivatableAbility
    {
    public:
        /** Constructor
         * @param cost The cost to activate the ability
         * @param effect The effect of the ability
         */
        ActivatedAbility(
            std::unique_ptr<costs::ICost> cost,
            std::unique_ptr<effects::IOneShotEffectDefinition> effect);

        [[nodiscard]] std::string display() const override;
        [[nodiscard]] std::string displayOption(size_t index) const override;

        [[nodiscard]] size_t optionsAmount() const override;

        [[nodiscard]] std::unique_ptr<effects::IOneShotEffect> createEffect(
            core::ExecutionContext exec_ctx,
            AbilityContext context) const override;

        /** Get the cost of the ability
         * @return The cost of the ability
         */
        [[nodiscard]] const costs::ICost *getCost() const;

        /** Get the effect of the ability
         * @return The effect of the ability
         */
        [[nodiscard]] const effects::IOneShotEffectDefinition *getEffect()
            const;

        [[nodiscard]] bool canActivate(
            core::ExecutionContext exec_ctx,
            const AbilityContext &context) const override;

        [[nodiscard]] std::unique_ptr<effects::IOneShotEffect> activate(
            core::ExecutionContext exec_ctx,
            AbilityContext context) const override;

        [[nodiscard]] std::unique_ptr<IAbility> clone() const override;

    private:
        std::unique_ptr<costs::ICost> m_cost;
        std::unique_ptr<effects::IOneShotEffectDefinition> m_effect;
    };
} // namespace dandan::abilities

#ifdef DANDAN_SERIALIZE
#include "dandan/serialization/JsonFactory.h"
#include "dandan/serialization/JsonTypeRegistry.h"
#include <nlohmann/json.hpp>
namespace dandan::serialization::registration
{
    using namespace dandan::abilities;
    using namespace dandan::serialization;
    using namespace dandan::costs;
    using namespace dandan::effects;

    inline const auto registeredActivatedAbility = []
    {
        AbilityRegistry::instance().registerType<ActivatedAbility>(
            "ActivatedAbility",
            [](const IAbility *ability)
            {
                auto json = nlohmann::json::object();
                const auto *activated{
                    dynamic_cast<const ActivatedAbility *>(ability),
                };
                json["cost"] =
                    JsonFactory<ICost>::create_json(activated->getCost());
                json["effect"] =
                    JsonFactory<IOneShotEffectDefinition>::create_json(
                        activated->getEffect());
                return json;
            },
            [](const nlohmann::json &json)
            {
                auto cost{JsonFactory<ICost>::create_product(json.at("cost"))};

                auto effect{
                    JsonFactory<IOneShotEffectDefinition>::create_product(
                        json.at("effect")),
                };
                return std::make_unique<ActivatedAbility>(std::move(cost),
                                                          std::move(effect));
            });
        return true;
    }();
} // namespace dandan::serialization::registration
#endif

#endif
