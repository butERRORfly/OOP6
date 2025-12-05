#pragma once
#include "interfaces/serializer.h"
#include "types_serializer.h"
#include <memory>
#include <string>

namespace game::providers {
    class SerializerFactory {
    public:
        static std::unique_ptr<Serializer> createSerializer(SerializerType type, 
                                                          const std::string& filename = "");
        static std::unique_ptr<Serializer> createFileSerializer(const std::string& filename);
        static std::unique_ptr<Serializer> createStreamSerializer();
    };
}