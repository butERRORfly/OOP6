#pragma once
#include "../interfaces/serializer.h"
#include <iostream>

namespace game::providers {
    class StreamStdSerializer : public Serializer {
    private:
        std::istream& input_;
        std::ostream& output_;
        
    public:
        StreamStdSerializer(std::istream& input = std::cin, std::ostream& output = std::cout);
        
        void serialize(const core::Npc& npc) override;
        std::shared_ptr<core::Npc> deserialize() override;
        bool hasData() override;
    };
}