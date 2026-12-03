#include "core/storage.hpp"
#include "core/types.hpp"
#include "test_util.hpp"
#include <cstdint>

using namespace memore::core;

int main() {
    MemoryStore store;
    CHECK(store.size() == 0);

    auto empty = store.recent(5);
    CHECK(empty.has_value());
    CHECK(empty->empty());

    for (int i = 1; i <= 3; ++i) {
        SessionRecord rec;
        rec.timestampMs    = i * 1000;
        rec.summary.nLevel = static_cast<uint8_t>(i);
        CHECK(store.save(rec).has_value());
    }

    CHECK(store.size() == 3);

    auto latestTwo = store.recent(2);
    CHECK(latestTwo.has_value());
    CHECK(latestTwo->size() == 2);
    CHECK((*latestTwo)[0].timestampMs == 3000);
    CHECK((*latestTwo)[1].timestampMs == 2000);

    auto all = store.recent(10);
    CHECK(all.has_value());
    CHECK(all->size() == 3);
    CHECK((*all)[2].timestampMs == 1000);

    store.clear();
    CHECK(store.size() == 0);

    return 0;
}
