#ifndef DANDAN_COMBATCOMPONENT_H
#define DANDAN_COMBATCOMPONENT_H
namespace dandan::core
{
    /** @struct CombatComponent
     * @brief Collection of combat relevant data
     */
    struct CombatComponent
    {
        /// The amount of damage marked.
        int marked_damage{};
        /// Whether this card is attacking.
        bool is_attacking{false};
        /// Whether this card has gotten blocked.
        bool is_blocked{false};
        /// Whether this card is blocking.
        bool blocking{false};
    };

} // namespace dandan::core
#endif
