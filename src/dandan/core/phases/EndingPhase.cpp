#include "dandan/core/phases/EndingPhase.h"
#include "dandan/core/CardTypes.h"
#include "dandan/core/CombatComponent.h"
#include "dandan/core/GameState.h"
#include "dandan/core/PriorityManager.h"
#include "dandan/utils/log.h"
#include <iostream>
#include <string>

namespace dandan::core
{

    EndingPhase::EndingPhase(ExecutionContext exec_ctx) : IPhase(exec_ctx) {};

    void EndingPhase::handleNextStep()
    {
        auto &game{context().state.get()};
        const auto &card_registry{context().cards.get()};
        auto &priority_manager{context().priority_manager.get()};
        auto &istream{context().input_manager.get().stream()};

        switch (m_step)
        {
        case Step::End:
            std::cout << "Handling end step\n";
            priority_manager.setPriorityToPlayer(game.activePlayer().getID(),
                                                 context());
            game.render(card_registry);
            m_step = Step::Cleanup;
            break;
        case Step::Cleanup:
            //         514.1. First, if the active player’s hand contains more
            //         cards than their maximum hand size (normally
            // seven), they discard enough cards to reduce their hand size to
            // that number. This turn-based action doesn’t use the stack.
            std::cout << "Handling cleanup step\n";
            game.render(card_registry);
            if (game.activePlayer().hand().getCards().size() >
                game.activePlayer().maxHandSize())
            {
                DLOGI << "Active player has more cards than their maximum "
                         "hand "
                         "size, discarding down to max hand size\n";
                while (game.activePlayer().hand().getCards().size() >
                       game.activePlayer().maxHandSize())
                {
                    std::cout
                        << "You have "
                        << game.activePlayer().hand().getCards().size()
                        << " cards in hand, but your maximum hand size is "
                        << game.activePlayer().maxHandSize()
                        << ". Please choose a card to discard: ";
                    try
                    {
                        std::string input;
                        std::getline(istream, input);
                        std::cout << "input recieved: " << input << '\n';
                        int card_id = std::stoi(input);
                        const auto *card =
                            card_registry.get(CardID::fromInt(card_id));
                        game.activePlayer().discardCard(*card, context());
                    }
                    catch (const std::exception &e)
                    {
                        std::cout << "Invalid input: " << e.what() << '\n';
                        throw e;
                    }
                }
            }

            // 514.2. Second, the following actions happen
            // simultaneously: all damage marked on permanents
            // (including phased-out permanents) is removed and all “until end
            // of turn” and “this turn” effects end. This turn-based action
            // doesn’t use the stack.

            for (auto &creature_id :
                 game.activePlayer().battlefield().permanents().at(
                     Type::Creature))
            {
                auto *creature{card_registry.get(creature_id)};
                auto &combat{creature->GetCombatComponent()};
                assert(combat.has_value());
                combat = CombatComponent{};
            }

            for (auto &creature_id :
                 game.nonActivePlayer().battlefield().permanents().at(
                     Type::Creature))
            {
                auto *creature{card_registry.get(creature_id)};
                auto &combat{creature->GetCombatComponent()};
                assert(combat.has_value());
                combat = CombatComponent{};
            }

            // FIXME: currently we are planning to store the undo effects to
            // apply here, but technically these are effects that should stop
            // applying
            game.applyEndOfTurnEffects(context());
            m_step = Step::Done;
            break;
            // LCOV_EXCL_START
        case Step::Done:
            assert(false && "Unreachable code in EndingPhase::handleNextStep");
            break;
        }
        // LCOV_EXCL_STOP
    }
    [[nodiscard]] std::unique_ptr<IPhase> EndingPhase::handle()
    {
        std::cout << "Handling " << name() << '\n';
        while (m_step != Step::Done)
        {
            handleNextStep();
        }
        return std::move(m_next_phase);
    }

    [[nodiscard]] std::string EndingPhase::name() const
    {
        return "Ending Phase";
    }

} // namespace dandan::core
