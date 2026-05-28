
#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>

static constexpr auto Build        = "-b";
static constexpr auto Declare      = "-D";
static constexpr auto Echo         = "-e";
static constexpr auto Filename     = "version";
static constexpr auto Init         = "-i";
static constexpr auto MajorVersion = "-M";
static constexpr auto MinorVersion = "-m";
static constexpr auto Postfix      = "\";";
static constexpr auto Prefix       = "static constexpr auto TSVersion = \"";
static constexpr auto ProgramName  = "version";
static constexpr auto build        = "b";
static constexpr auto majorVersion = "M";
static constexpr auto minorVersion = "m";

std::vector<std::string> split(const std::string& str, const std::string& sep) {
    std::vector<std::string> words;
    std::string  work = str;
    size_t pos = std::string::npos;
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

static void read_version(std::map<std::string, std::string>& settings) {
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

    if (!settings[Declare].empty()) {
        line = line.substr(std::string(Prefix).size());
        line = line.substr(0, line.size() - std::string(Postfix).size());
    }

    auto words = split(line, ".");
    if (words.size() != 3) {
        std::cerr << "\"" << settings[Filename] << "\" does not appear to be a version file.\n";
        exit(-1);
    }
    settings[majorVersion] = words[0];
    settings[minorVersion] = words[1];
    settings[build] = "+" + words[2];
}

static void write_version(std::map<std::string, std::string>& settings) {
    int major = std::stoi(settings[majorVersion]);
    int minor = std::stoi(settings[minorVersion]);
    int bld = 0;
    bool inc = settings[build][0] == '+';

    if (major == 0) {
        std::cerr << "\"" << settings[Filename] << "\" does not appear to be a version file.\n";
        exit(-1);
    }

    if (settings[Init].empty()) {
        if (settings[build].size() > size_t(1)) bld = std::stoi(settings[build].substr(1));
        else bld = 0;
        if (inc) ++bld;
        else --bld;
    }

    std::ofstream file(settings[Filename]);
    if (!file.is_open()) {
        std::cerr << "Unable to open \"" << settings[Filename] << "\" for writing\n";
        exit(-1);
    }
    if (!settings[Declare].empty()) file << "static constexpr auto TSVersion = \"";
    file << major << "." << minor << "." << bld;
    if (!settings[Declare].empty()) file << "\";";
    file << "\n";
    if (settings[Echo] == "+") std::cout << settings[Filename] << ": " << major << "." << minor << "." << bld << "\n";
    file.close();
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv, &argv[argc]);

    std::map<std::string, std::string> settings {
        { MajorVersion, "" },
        { MinorVersion, "" },
        { Build,        "" },
        { Declare,      "" },
        { Filename,     "version" },
        { ProgramName,  argv[0] },
        { Init,         "" },
        { Echo,         "" }
    };

    settings[majorVersion] = "1";
    settings[minorVersion] = "0";
    settings[build] = "+0";

    while (!args.empty()) {
        auto arg = args.front();
        args.erase(args.begin(), args.begin() + 1);
        if (arg == MajorVersion && !args.empty())      { settings[MajorVersion] = args.front(); args.erase(args.begin(), args.begin() + 1); }
        else if (arg == MinorVersion && !args.empty()) { settings[MinorVersion] = args.front(); args.erase(args.begin(), args.begin() + 1); }
        else if (arg == Build)   { settings[Build] = arg.substr(0, 1); }
        else if (arg == Init)    { settings[Init] = "+"; }
        else if (arg == Declare) { settings[Declare] = "+"; }
        else if (arg == Echo)    { settings[Echo] = "+"; }
        else if (arg.front() == '-') continue;
        else settings[Filename] = arg;
    }

    if (settings[Init].empty()) read_version(settings);

    if (!settings[MajorVersion].empty()) settings[majorVersion] = settings[MajorVersion];
    if (!settings[MinorVersion].empty()) settings[minorVersion] = settings[MinorVersion];
    if (!settings[Build].empty())        settings[build][0] = settings[Build][0];

    write_version(settings);
    return 0;
}
