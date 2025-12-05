#include "../../../include/providers/implementations/stream_std_serializer.h"
#include "../../../include/core/factory_npc.h"

namespace game::providers {
    StreamStdSerializer::StreamStdSerializer(std::istream& input, std::ostream& output)
        : input_(input), output_(output) {}
    
    void StreamStdSerializer::serialize(const core::Npc& npc) {
        output_ << npc << std::endl;
    }
    
    std::shared_ptr<core::Npc> StreamStdSerializer::deserialize() {
        output_ << "Enter NPC (Type Name X Y): ";
        return core::NpcFactory::createFromStream(input_);
    }
    
    bool StreamStdSerializer::hasData() {
        return input_.good();
    }
}