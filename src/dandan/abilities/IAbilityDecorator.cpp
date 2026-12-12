#include "dandan/abilities/IAbilityDecorator.h"

namespace dandan::abilities
{
    IAbilityDecorator::IAbilityDecorator(std::unique_ptr<IAbility> ability)
        : m_ability{std::move(ability)} {};

    const IAbility *IAbilityDecorator::getInnerAbility() const
    {
        return m_ability.get();
    }

} // namespace dandan::abilities
