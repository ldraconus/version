
#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>

static constexpr auto MajorVersion = "-M";
static constexpr auto MinorVersion = "-m";
static constexpr auto Build        = "-b";
static constexpr auto majorVersion = "M";
static constexpr auto minorVersion = "m";
static constexpr auto build        = "b";
static constexpr auto Init         = "-i";
static constexpr auto Filename     = "version";
static constexpr auto ProgramName  = "version";

std::vector<std::string> split(const std::string& str, const std::string& sep) {
    std::vector<std::string> words;
    std::string  work = str;
    size_t pos = -1;
    while ((pos = work.find(sep)) != std::string::npos) {
        words.push_back(work.substr(0, pos));
        work = work.substr(pos + sep.length());
    }
    words.push_back(work);
    return words;
}

std::vector<std::string> split(const std::string& str, const char sep) {
    char buffer[2] = { sep, '\0' };
    std::string strSep(buffer);
    return split(str, strSep);
}

static void read_version(std::map<std::string, std::string> settings) {
    std::ifstream file(settings[Filename]);
    if (!file.is_open()) {
        std::cerr << "Unable to open \"" << settings[Filename] << "\" for reading\n";
        exit(-1);
    }
    std::string line;
    if (!std::getline(file, line)) {
        std::cerr << "\"" << settings[Filename] <<"\" was empty. Perhaps you need to initialize it?\n";
        file.close();
        exit(-1);
    }
    file.close();

    auto words = split(line, ".");
    if (words.size() != 3) {
        std::cerr << "\"" << settings[Filename] << "\" does not appear to be a version file.\n";
        exit(-1);
    }
    settings[majorVersion] = words[0];
    settings[minorVersion] = words[1];
    settings[build] = settings[build][0] + words[2];
}

static void write_version(std::map<std::string, std::string> settings) {
    int major = std::stoi(settings[majorVersion]);
    int minor = std::stoi(settings[minorVersion]);
    int bld = std::stoi(settings[build].substr(1));
    bool inc = build[0] == '+';

    if (major == 0) {
        std::cerr << "\"" << settings[Filename] << "\" does not appear to be a version file.\n";
        exit(-1);
    }

    std::ofstream file(settings[Filename]);
    if (!file.is_open()) {
        std::cerr << "Unable to open \"" << settings[Filename] << "\" for writing\n";
        exit(-1);
    }
    file << major << "." << minor << "." << (bld + (settings[Init].empty() ? (inc ? 1 : -1) : 0));
    file.close();
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv, &argv[argc]);

    std::map<std::string, std::string> settings {
        { MajorVersion, "1" },
        { MinorVersion, "0" },
        { Build,        "+" },
        { Filename,     "" },
        { ProgramName,  argv[0] },
        { Init,         "" }
    };

    settings[majorVersion] = settings[MajorVersion];
    settings[minorVersion] = settings[MinorVersion];
    settings[build] = settings[Build] + "0";

    while (!args.empty()) {
        auto arg = args.front();
        args.erase(args.begin(), args.begin() + 1);
        if (arg == MajorVersion && !args.empty()) { settings[majorVersion] = args.front(); args.erase(args.begin(), args.begin() + 1); }
        else if (arg == MinorVersion && !args.empty()) { settings[minorVersion] = args.front(); args.erase(args.begin(), args.begin() + 1); }
        else if (arg == Build && !args.empty()) { settings[build] = settings[Build] + args.front(); args.erase(args.begin(), args.begin() + 1); }
        else if (arg == Init) { settings[Init] = "+"; }
        else if (arg.front() == '+') continue;
        else settings[Filename] = arg;
    }

    if (settings[majorVersion].empty() &&
        settings[minorVersion].empty() &&
        settings[build] == "-") {
        if (settings[Filename].empty()) {
            std::cerr << "Usage: " << ProgramName << " [-M major_version] [-m minor_version ] [-b-] <version_file>\n";
            return -1;
        }
        read_version(settings);
        std::cout << settings[Filename] << " " << settings[majorVersion] << " ." << settings[minorVersion] << "." << settings[build].substr(1) << "\n";
        return  0;
    }

    if (settings[Init].empty()) read_version(settings);
    write_version(settings);
    return 0;
}
