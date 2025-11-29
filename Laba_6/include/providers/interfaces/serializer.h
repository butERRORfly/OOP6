#pragma once
#include <memory>

namespace game::core {
    class Npc;
}

namespace game::providers {
    class Serializer {
    public:
        virtual ~Serializer() = default;
        virtual void serialize(const core::Npc& npc) = 0;
        virtual std::shared_ptr<core::Npc> deserialize() = 0;
        virtual bool hasData() = 0;
    };
}