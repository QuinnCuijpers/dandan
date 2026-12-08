
#include "dandan/core/actions/ActivateAbilityAction.h"
#include "dandan/abilities/IActivatableAbility.h"
#include "dandan/effects/one_shot/IOneShotEffect.h"
#include <memory>

namespace dandan::core
{

    ActivateAbilityAction::ActivateAbilityAction(
        const abilities::IActivatableAbility *ability,
        abilities::AbilityContext context)
        : m_ability(ability), m_context(std::move(context))
    {
    }
    std::unique_ptr<effects::IOneShotEffect> ActivateAbilityAction::
        createEffect(core::ExecutionContext exec_ctx)
    {

        return m_ability->activate(exec_ctx, m_context);
    }
} // namespace dandan::core
