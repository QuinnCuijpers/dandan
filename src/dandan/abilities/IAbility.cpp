#include "dandan/abilities/IAbility.h"
#include <stdexcept>

namespace dandan::abilities
{
    std::string IAbility::display() const
    {
        throw std::runtime_error("Unimplemented display for " +
                                 std::string(typeid(*this).name()));
    }
} // namespace dandan::abilities
