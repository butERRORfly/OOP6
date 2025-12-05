#include "../../include/providers/factory_serializer.h"
#include "../../include/providers/implementations/file_txt_serializer.h"
#include "../../include/providers/implementations/stream_std_serializer.h"

namespace game::providers {
    std::unique_ptr<Serializer> SerializerFactory::createSerializer(SerializerType type, 
                                                                  const std::string& filename) {
        switch (type) {
            case SerializerType::FileTxt:
                return std::make_unique<FileTxtSerializer>(filename);
            case SerializerType::StreamStd:
                return std::make_unique<StreamStdSerializer>();
            default:
                return nullptr;
        }
    }
    
    std::unique_ptr<Serializer> SerializerFactory::createFileSerializer(const std::string& filename) {
        return std::make_unique<FileTxtSerializer>(filename);
    }
    
    std::unique_ptr<Serializer> SerializerFactory::createStreamSerializer() {
        return std::make_unique<StreamStdSerializer>();
    }
}