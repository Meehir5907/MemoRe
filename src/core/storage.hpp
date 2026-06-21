#pragma once

#include "core/types.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <vector>

namespace memore::core {

struct SessionRecord {
    int64_t timestampMs = 0;
    SessionSummary summary{};
};

class SessionStore {
  public:
    virtual ~SessionStore()                                                                 = default;

    virtual std::expected<void, CoreError> save(const SessionRecord &record)                = 0;
    virtual std::expected<std::vector<SessionRecord>, CoreError> recent(size_t limit) const = 0;
};

class MemoryStore final : public SessionStore {
  public:
    std::expected<void, CoreError> save(const SessionRecord &record) override {
        records_.push_back(record);
        return {};
    }

    std::expected<std::vector<SessionRecord>, CoreError> recent(size_t limit) const override {
        const size_t count = std::min(limit, records_.size());
        std::vector<SessionRecord> out;
        out.reserve(count);
        for (size_t i = 0; i < count; ++i)
            out.push_back(records_[records_.size() - 1 - i]);
        return out;
    }

    size_t size() const noexcept { return records_.size(); }
    void clear() noexcept { records_.clear(); }

  private:
    std::vector<SessionRecord> records_;
};

} // namespace memore::core
