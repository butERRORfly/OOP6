#include "../../../include/providers/implementations/file_txt_serializer.h"
#include "../../../include/core/factory_npc.h"

namespace game::providers {
    FileTxtSerializer::FileTxtSerializer(const std::string& filename) 
        : filename_(filename) {
        output_.open(filename_, std::ios::app);
    }
    
    FileTxtSerializer::~FileTxtSerializer() {
        if (output_.is_open()) output_.close();
        if (input_.is_open()) input_.close();
    }
    
    void FileTxtSerializer::serialize(const core::Npc& npc) {
        if (output_.is_open()) {
            output_ << core::npcTypeToString(npc.getType()) << " "
                   << npc.getName() << " "
                   << npc.getPosition().x << " "
                   << npc.getPosition().y << std::endl;
        }
    }
    
    bool FileTxtSerializer::hasData() {
        if (!input_.is_open()) {
            input_.open(filename_);
        }
        return input_.is_open() && input_.peek() != EOF;
    }

    std::shared_ptr<core::Npc> FileTxtSerializer::deserialize() {
        if (!input_.is_open()) {
            input_.open(filename_);
        }
        
        if (input_.peek() == EOF) {
            return nullptr;
        }
        
        return core::NpcFactory::createFromStream(input_);
    }
}