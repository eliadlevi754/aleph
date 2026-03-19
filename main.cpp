#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file>" << std::endl;
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Failed to open file " << argv[1] << std::endl;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string code = buffer.str();
    //std::cout << code << std::endl;
    std::ofstream output;
    output.open("test.cpp");
    if (!output.is_open()) {
        std::cerr << "Failed to open file " << argv[1] << std::endl;
    }
    else {
        output << "#include <iostream>" << std::endl;
        output << "int main(){" << std::endl;
    }
    std::string curToken;
    //std::cout << code.length() << std::endl;
    std::string printed;
    for (int i = 0; i < code.length(); i++) {
        if (isspace(code[i])) {
            continue;
        }
        curToken += code[i];
        if (curToken == "כתוב") {
            curToken.clear();
            printed.clear();

            // Skip any spaces between 'כתוב' and '$'
            int j = i + 1;
            while (j < code.size() && code[j] == ' ') j++;

            if (j < code.size() && code[j] == '$') {
                size_t start = j + 1;
                size_t end = code.find('$', start);
                if (end != std::string::npos) {
                    printed = code.substr(start, end - start);
                    output << "std::cout << \"" << printed << "\";" << std::endl;
                    i = end;
                }
            }
        }
        if (curToken == "שכתוב") {
            curToken.clear();
            printed.clear();

            // Skip any spaces between 'כתוב' and '$'
            int j = i + 1;
            while (j < code.size() && code[j] == ' ') j++;

            if (j < code.size() && code[j] == '$') {
                size_t start = j + 1;
                size_t end = code.find('$', start);
                if (end != std::string::npos) {
                    printed = code.substr(start, end - start);

                    output << "std::cout << \"" << printed << "\" << '\\n';" << std::endl;
                    i = end;
                }
            }

        }
        if (curToken == "שלם") {
            i++;
            curToken.clear();
            int j = i + 1;
            while (i < code.size() && code[i] == ' ') i++;
            while (code[i] != ' ' && code[i] != '=') {
                curToken += code[i];
                i++;
            }
            //std::cout << curToken;
            std::string varName = curToken;
            curToken.clear();
            i++;
            if (code[i] == '=') {
                i += 1;
                i++;
            }
            while (code[i] != '.') {
                curToken += code[i];
                i++;
            }
            std::string value = curToken;
            output << "int " << varName << " = " << value << "; \n" << std::endl;
        }



    }

    output << "return 0;" << std::endl;

    output << "}" << std::endl;
    output.close();
    system("g++ test.cpp -o test");
    system("sudo ./test");
    return 0;
}