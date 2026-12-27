#ifndef DANDAN_COMBATCOMPONENT_H
#define DANDAN_COMBATCOMPONENT_H
namespace dandan::core
{
    struct CombatComponent
    {
        int marked_damage{};
        bool is_attacking{false};
        bool is_blocked{false};
        bool blocking{false};
    };

} // namespace dandan::core
#endif
