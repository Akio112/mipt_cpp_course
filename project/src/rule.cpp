#include "rule.h"

#include <algorithm>
#include <utility>

namespace nano_edr {

RuleBase::RuleBase(const std::string& id, Severity severity)
    : id_(id), severity_(severity) {}

void RuleBase::AddAction(const std::string& action) {
    actions_.push_back(action);
}

MatchRule::MatchRule(const std::string& id, Severity severity)
    : RuleBase(id, severity) {}

void MatchRule::AddCondition(std::unique_ptr<ICondition> condition) {
    conditions_.push_back(std::move(condition));
}

bool MatchRule::Check(const Event& event) {
    if (!std::ranges::all_of(conditions_, [&event](const auto& part) {
            return part->Matches(event);
        })) return false;
    CountHit();
    return true;
}

SequenceRule::SequenceRule(const std::string& id, Severity severity,
                           uint64_t window_ms)
    : RuleBase(id, severity), window_ms_(window_ms) {}

void SequenceRule::SetFirst(std::unique_ptr<ICondition> condition) {
    first_ = std::move(condition);
}

void SequenceRule::SetSecond(std::unique_ptr<ICondition> condition) {
    second_ = std::move(condition);
}

bool SequenceRule::Check(const Event& event) {
    if (!first_ || !second_) return false;

    const uint64_t now = event.ts().ms;
    std::erase_if(pending_, [this, now](const Pending& item) {
        return now >= item.ts_ms && now - item.ts_ms > window_ms_;
    });

    if (second_->Matches(event)) {
        const auto it = std::ranges::find_if(pending_, [&](const Pending& item) {
            return now >= item.ts_ms && Linked(item, event);
        });
        if (it != pending_.end()) {
            pending_.erase(it);
            CountHit();
            return true;
        }
    }
    if (first_->Matches(event)) {
        pending_.push_back({now, event.pid()});
    }
    return false;
}

bool SequenceRule::Linked(const Pending& first, const Event& second) const {
    if (child_of_prev_) {
        if (model_ == nullptr) return false;
        const ProcessRecord* proc = model_->FindProcess(second.pid());
        return proc != nullptr && proc->ppid == first.pid;
    }
    if (same_pid_) return first.pid == second.pid();
    return true;
}

LambdaRule::LambdaRule(const std::string& id, Severity severity,
                       Predicate predicate)
    : RuleBase(id, severity), predicate_(std::move(predicate)) {}

bool LambdaRule::Check(const Event& event) {
    if (!predicate_ || !predicate_(event)) return false;
    CountHit();
    return true;
}

}  // namespace nano_edr
