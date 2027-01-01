#include "dandan/conditions/SummoningSicknessCondition.h"
#include "dandan/core/Card.h"
#include <iostream>
#include <optional>

namespace dandan::conditions
{

    SummoningSicknessCondition::SummoningSicknessCondition(core::CardID card_id)
        : m_card_id(card_id)
    {
    }

    bool SummoningSicknessCondition::isSatisfied(
        const core::ExecutionContext exec_ctx,
        [[maybe_unused]] std::optional<effects::EffectContext> context) const
    {

        const auto &card_registry{exec_ctx.cards.get()};

        const auto *card = card_registry.get(m_card_id);
        const auto &combat{card->GetCombatComponent()};

        std::cout << "Checking summoning sickness condition for card "
                  << card->getData().name
                  << " (CardID: " << card->getID().getID() << ")\n";
        std::cout << "Card state: tapped=" << std::boolalpha
                  << card->getTapped()
                  << ", summoning_sick=" << card->getSummoningSickness();
        if (combat.has_value())
        {
            std::cout << ", is_attacking=" << combat->is_attacking << "\n";
            return card->getSummoningSickness() || combat->is_attacking;
        }
        // TODO: consider splitting this into two conditions, one for summoning
        // sickness and one for attacking status
        return card->getSummoningSickness();
    }

    [[nodiscard]] std::unique_ptr<ICondition> SummoningSicknessCondition::
        clone() const
    {
        return std::make_unique<SummoningSicknessCondition>(m_card_id);
    }

} // namespace dandan::conditions
