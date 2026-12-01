#ifndef DANDAN_ICONDITION_H
#define DANDAN_ICONDITION_H

#include "dandan/core/ExecutionContext.h"
#include "dandan/effects/EffectContext.h"
#include <memory>
#include <optional>

namespace dandan::core
{
    class Game;
}

namespace dandan::conditions
{
    /**
     * @brief Base interface for conditions
     * @class ICondition
     */
    class ICondition
    {
    public:
        ICondition() = default;
        ICondition(const ICondition &) = delete;
        ICondition(ICondition &&) = delete;
        ICondition &operator=(const ICondition &) = delete;
        ICondition &operator=(ICondition &&) = delete;
        virtual ~ICondition() = default;

        // TODO: consider changing defaults for exec_ctx
        /**
         * @param exec_ctx The execution context for which to check whether the
         * condition is satisfied.
         * @param context The effect context for the condition, if available.
         * Some conditions require context and assert that context is available.
         * @returns true if the condition is satisfied, false otherwise.
         */
        [[nodiscard]] virtual bool isSatisfied(
            core::ExecutionContext exec_ctx,
            std::optional<effects::EffectContext> context =
                std::nullopt) const = 0;

        /**
         * Creates a copy of the condition.
         * @returns A unique pointer to a cloned condition.
         */
        [[nodiscard]] virtual std::unique_ptr<ICondition> clone() const = 0;
    };

} // namespace dandan::conditions
#endif
