#include "dandan/abilities/WithDamage.h"
#include "dandan/abilities/AbilityContext.h"
#include "dandan/abilities/EventTriggeredAbility.h"
#include "dandan/abilities/IAbility.h"
#include "dandan/core/GameState.h"
#include "dandan/effects/one_shot/IOneShotEffect.h"
#include <iostream>
#include <memory>

namespace dandan::abilities
{
    WithDamage::WithDamage(std::unique_ptr<IAbility> ability)
        : IAbilityDecorator(std::move(ability)) {};

    WithDamage::WithDamage(std::unique_ptr<IAbility> ability, int damage)
        : IAbilityDecorator(std::move(ability)), m_damage{damage}
    {
    }

    [[nodiscard]] bool WithDamage::canActivate(
        [[maybe_unused]] core::ExecutionContext exec_ctx,
        [[maybe_unused]] const AbilityContext &context) const
    {

        const auto *inner =
            dynamic_cast<const IActivatableAbility *>(m_ability.get());
        return (inner != nullptr) && inner->canActivate(exec_ctx, context);
    }

    [[nodiscard]] size_t WithDamage::optionsAmount() const
    {
        const auto *inner =
            dynamic_cast<const IActivatableAbility *>(m_ability.get());
        return inner != nullptr ? inner->optionsAmount() : 1;
    }

    [[nodiscard]] bool WithDamage::resolvesImmediately() const
    {
        if (auto *ability =
                dynamic_cast<IActivatableAbility *>(m_ability.get()))
        {
            return ability->resolvesImmediately();
        }
        return false;
    }

    [[nodiscard]] std::unique_ptr<effects::IOneShotEffect> WithDamage::activate(
        core::ExecutionContext exec_ctx, AbilityContext context) const
    {
        if (resolvesImmediately())
        {
            return createEffect(exec_ctx, context);
        }

        auto *card = exec_ctx.cards.get().get(context.source_card_id);
        exec_ctx.state.get().stack().push(BoundAbility{
            *this, card, context.chosen_mode_index, context.text_replacements});
        return nullptr;
    }

    std::string WithDamage::display() const
    {
        std::string res{};
        res += m_ability->display() + ". ";
        res += "This Card deals ";
        res += std::to_string(m_damage);
        res += " damage to you";
        return res;
    }

    std::string WithDamage::displayOption(size_t index) const
    {
        std::string res{};
        res += m_ability->displayOption(index) + ". ";
        res += "This Card deals ";
        res += std::to_string(m_damage);
        res += " damage to you";
        return res;
    }

    int WithDamage::getDamage() const
    {
        return m_damage;
    }

    bool WithDamage::appliesTo(const events::IEvent &event,
                               abilities::AbilityContext context) const
    {
        if (const auto *eventTriggeredAbility =
                dynamic_cast<const EventTriggeredAbility *>(m_ability.get()))
        {
            return eventTriggeredAbility->appliesTo(event, std::move(context));
        }
        return false;
    }

    std::unique_ptr<effects::IOneShotEffect> WithDamage::createEffect(
        core::ExecutionContext exec_ctx, AbilityContext context) const
    {
        auto &game{exec_ctx.state.get()};

        std::cout << "Resolving WithDamage decorator\n";
        auto player_id{context.controller_id};
        auto &player{game.getPlayer(player_id)};
        player.takeDamage(m_damage, exec_ctx);
        return m_ability->createEffect(exec_ctx, context);
    }

    [[nodiscard]] std::unique_ptr<IAbility> WithDamage::clone() const
    {
        return std::make_unique<WithDamage>(m_ability->clone(), m_damage);
    }
} // namespace dandan::abilities
