#include <gtest/gtest.h>
#include "../../../include/providers/factory_serializer.h"

using namespace game::providers;

TEST(SerializerFactoryTest, CreateFileSerializer) {
    auto serializer = SerializerFactory::createFileSerializer("test.txt");
    EXPECT_NE(serializer, nullptr);
    std::remove("test.txt");
}

TEST(SerializerFactoryTest, CreateStreamSerializer) {
    auto serializer = SerializerFactory::createStreamSerializer();
    EXPECT_NE(serializer, nullptr);
}