#include "dandan/effects/one_shot/AttackEffect.h"
#include "dandan/core/GameState.h"
#include "dandan/core/phases/CombatPhase.h"
#include <memory>
#include <utility>

namespace dandan::effects
{
    AttackEffect::AttackEffect(core::Card &creature, EffectContext context)
        : IOneShotEffect(std::move(context)), m_creature{creature}
    {
    }

    std::unique_ptr<IOneShotEffect> AttackEffect::copy() const
    {
        return std::make_unique<AttackEffect>(m_creature, getEffectContext());
    }

    std::unique_ptr<events::IEvent> AttackEffect::apply_impl(
        [[maybe_unused]] core::ExecutionContext exec_ctx) const
    {
        auto &game{exec_ctx.state.get()};

        std::cout << "Applying attack effect\n";
        if (auto *combat_phase{
                dynamic_cast<core::CombatPhase *>(game.phase().get()),
            };
            combat_phase != nullptr)
        {
            if (auto &combat = m_creature.GetCombatComponent();
                combat.has_value())
            {
                combat->is_attacking = true;
                combat_phase->addAttacker(&m_creature);
            }
        }
        // should add check for vigilance but its not relevant in dandan
        m_creature.setTapped(true);
        return nullptr;
    }
} // namespace dandan::effects
