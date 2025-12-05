#include "../../include/core/factory_npc.h"

namespace game::core {
    std::shared_ptr<Npc> NpcFactory::createNpc(NpcType type, const std::string& name, const Position& pos) {
        switch (type) {
            case NpcType::KnightErrant:
                return std::make_shared<KnightErrant>(name, pos);
            case NpcType::Slaver:
                return std::make_shared<Slaver>(name, pos);
            case NpcType::Squirrel:
                return std::make_shared<Squirrel>(name, pos);
            default:
                return nullptr;
        }
    }
    
    std::shared_ptr<Npc> NpcFactory::createFromStream(std::istream& is) {
        std::string typeStr, name;
        int x, y;
        
        if (is >> typeStr >> name >> x >> y) {
            NpcType type = stringToNpcType(typeStr);
            Position pos(x, y);
            return createNpc(type, name, pos);
        }
        return nullptr;
    }
}