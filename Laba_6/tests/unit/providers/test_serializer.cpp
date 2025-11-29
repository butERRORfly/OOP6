#include <gtest/gtest.h>
#include <sstream>
#include <fstream>
#include "../../../include/providers/implementations/file_txt_serializer.h"
#include "../../../include/providers/implementations/stream_std_serializer.h"
#include "../../../include/knight_errant.h"

using namespace game::core;
using namespace game::providers;

TEST(SerializerTest, FileSerializerCreateFile) {
    const std::string testFile = "test_serialize.txt";
    auto knight = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    
    {
        FileTxtSerializer serializer(testFile);
        serializer.serialize(*knight);
    }
    
    std::ifstream file(testFile);
    EXPECT_TRUE(file.is_open());
    file.close();
    std::remove(testFile.c_str());
}

TEST(SerializerTest, StreamSerializerOutput) {
    std::stringstream input;
    std::stringstream output;
    StreamStdSerializer serializer(input, output);
    
    auto knight = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    
    serializer.serialize(*knight);
    EXPECT_FALSE(output.str().empty());
}