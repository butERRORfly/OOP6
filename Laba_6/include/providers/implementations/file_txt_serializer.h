#pragma once
#include "../interfaces/serializer.h"
#include <fstream>
#include <string>

namespace game::providers {
    class FileTxtSerializer : public Serializer {
    private:
        std::string filename_;
        std::ifstream input_;
        std::ofstream output_;
        
    public:
        FileTxtSerializer(const std::string& filename);
        ~FileTxtSerializer();
        
        void serialize(const core::Npc& npc) override;
        std::shared_ptr<core::Npc> deserialize() override;
        bool hasData() override;
    };
}