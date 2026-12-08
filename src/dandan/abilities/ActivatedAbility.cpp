#include "dandan/abilities/ActivatedAbility.h"
#include "dandan/abilities/AbilityContext.h"
#include "dandan/core/GameState.h"
#include "dandan/effects/one_shot/IOneShotEffect.h"
#include "dandan/effects/one_shot/IOneShotEffectDefinition.h"
#include <iostream>
#include <memory>

namespace dandan::abilities
{
    ActivatedAbility::ActivatedAbility(
        std::unique_ptr<costs::ICost> cost,
        std::unique_ptr<effects::IOneShotEffectDefinition> effect)
        : m_cost(std::move(cost)), m_effect(std::move(effect))
    {
    }

    std::string ActivatedAbility::display() const
    {
        std::string res{};
        if (m_cost)
        {
            res += m_cost->display();
        }
        if (m_effect)
        {
            res += m_effect->display();
        }
        return res;
    }

    // TODO: for now there are no activated abilities with options
    std::string ActivatedAbility::displayOption(
        [[maybe_unused]] size_t index) const
    {
        return display();
    }

    // TODO: for now there are no activated abilities with options
    size_t ActivatedAbility::optionsAmount() const
    {
        return 1;
    }

    std::unique_ptr<effects::IOneShotEffect> ActivatedAbility::createEffect(
        [[maybe_unused]] core::ExecutionContext exec_ctx,
        [[maybe_unused]] AbilityContext context) const
    {
        std::cout << "Resolving Activated ability\n";
        m_cost->pay(exec_ctx, context);
        return m_effect->bind(exec_ctx,
                              effects::EffectContext(context.controller_id));
    }

    const costs::ICost *ActivatedAbility::getCost() const
    {
        return m_cost.get();
    }

    const effects::IOneShotEffectDefinition *ActivatedAbility::getEffect() const
    {
        return m_effect.get();
    }

    bool ActivatedAbility::canActivate(core::ExecutionContext exec_ctx,
                                       const AbilityContext &context) const
    {
        const auto &card_registry{exec_ctx.cards.get()};
        auto &game{exec_ctx.state.get()};

        if (m_cost)
        {
            const auto *source_card = card_registry.get(context.source_card_id);
            return m_cost->canPay(
                *source_card, game.getPlayer(source_card->getControllerID()));
        }
        return true;
    }

    [[nodiscard]] std::unique_ptr<effects::IOneShotEffect> ActivatedAbility::
        activate(core::ExecutionContext exec_ctx, AbilityContext context) const
    {
        m_cost->pay(exec_ctx, context);

        auto *card = exec_ctx.cards.get().get(context.source_card_id);
        exec_ctx.state.get().stack().push(BoundAbility{
            *this, card, context.chosen_mode_index, context.text_replacements});
        return nullptr;
    }

    std::unique_ptr<IAbility> ActivatedAbility::clone() const
    {
        return std::make_unique<ActivatedAbility>(m_cost->clone(),
                                                  m_effect->clone());
    }

} // namespace dandan::abilities
