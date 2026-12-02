#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>

int main(int argc, char *argv[]) {
    std::vector<std::string> args(argv, argv + argc);

    if (argc < 2) {
        std::cerr << "Usage: " << args[0] << " <file list>" << std::endl;
        return EXIT_FAILURE;
    }

    std::filesystem::create_directory("include");
    std::filesystem::create_directory("src");

    std::ofstream headerFile("include/assets.h");
    //header guard
    headerFile << "#ifndef ASSETS_H" << std::endl;
    headerFile << "#define ASSETS_H" << std::endl;
    //sdl types
    headerFile << "#include <SDL3/SDL_stdinc.h>" << std::endl;
    //c linkage
    headerFile << "#ifdef __cplusplus" << std::endl;
    headerFile << "extern \"C\" {" << std::endl;
    headerFile << "#endif" << std::endl<<std::endl;


    std::ofstream dataFile("src/assets.c");
    dataFile << "#include \"assets.h\"" << std::endl;

    for (int i = 1; i < argc; i++) {
        std::string fileName = std::filesystem::path(args[i]).filename().string();
        if (fileName[0] == '0' || fileName[0] == '1' || fileName[0] == '2' || fileName[0] == '3' || fileName[0] == '4' || fileName[0] == '5' || fileName[0] == '6' || fileName[0] == '7' || fileName[0] == '8' || fileName[0] == '9') {
            fileName = "file_" + fileName; // NOLINT(*-inefficient-string-concatenation)
        }
        for (int j = 0; j < fileName.length(); j++) {
            if (fileName[j] == '.' || fileName[j] == ' ' || fileName[j] == '-') {
                fileName[j] = '_';
            }
        }
        std::ifstream assetFile(args[i], std::ios::binary);
        if (!assetFile.is_open()) {
            std::cerr << "Could not open file " << args[i] << std::endl;
            continue;
        }

        uint64_t bytesWritten = std::filesystem::file_size(args[i]);
        std::vector<uint8_t> fileBytes;
        fileBytes.resize(bytesWritten);
        assetFile.read(reinterpret_cast<char*>(fileBytes.data()), static_cast<std::streamsize>(bytesWritten));

        dataFile << "const Uint8 "<<fileName<<"_data[] = {";
        // dataFile << std::hex;
        for (uint64_t j = 0; j < bytesWritten; j++) {
            auto byte = fileBytes[j];
            dataFile << static_cast<int>(byte);
            //non hex is actually smaller
            if (j != (bytesWritten - 1)) {
                dataFile << ", ";
            }
        }
        dataFile << "};" << std::endl;
        //wright the size
        dataFile << "const int "<<fileName<<"_size = " << bytesWritten << ";" << std::endl;
        headerFile << "extern const int "<<fileName<<"_size;" << std::endl;
        headerFile << "extern const Uint8 "<<fileName<<"_data[];" << std::endl;

        assetFile.close();
    }

    //close the c linkage
    headerFile << std::endl << "#ifdef __cplusplus" << std::endl;
    headerFile << "}" << std::endl;
    headerFile << "#endif" << std::endl;

    //close the header guard
    headerFile << "#endif" << std::endl;
    headerFile.close();
    dataFile.close();

    return EXIT_SUCCESS;
}