#include <raylib.h>
#include <print>
#include <vector>
#include <algorithm>
#include <functional>

std::string GetHeaderFileName(const std::string &path)
{
    return std::string(GetFileNameWithoutExt(path.c_str())).append(".h");
}

struct Exporter
{
    std::vector<std::string> extensions;
    std::function<bool(const std::string &path)> export_func;
};

Exporter FontExporter{
    {".ttf", ".otf", ".fnt", ".bdf"},
    [](const std::string &path) -> bool
    {
        Font font = LoadFont(path.c_str());
        return ExportFontAsCode(font, GetHeaderFileName(path).c_str());
    }};

Exporter WaveExporter{
    {".wav"},
    [](const std::string &path) -> bool
    {
        Wave wave = LoadWave(path.c_str());
        return ExportWaveAsCode(wave, GetHeaderFileName(path).c_str());
    }};

Exporter ImageExporter{
    {".png", ".bmp", ".tga", ".jpg", ".gif", ".pic", ".hdr", ".pnm", ".psd"},
    [](const std::string &path) -> bool
    {
        Image image = LoadImage(path.c_str());
        return ExportImageAsCode(image, GetHeaderFileName(path).c_str());
    }};

std::vector<Exporter> exporters = {FontExporter, WaveExporter, ImageExporter};

bool ExportFileAsCode(const std::string &path)
{
    auto ext_c_str = GetFileExtension(path.c_str());
    if (!ext_c_str)
        return false;
    std::string extension = ext_c_str;

    for (auto &exp : exporters)
    {
        if (std::ranges::any_of(exp.extensions, [&](const std::string &e)
                                { return e == extension; }))
        {
            bool success = exp.export_func(path);
            if (success)
            {
                std::println("Exported {} as code.", path);
            }
            else
            {
                std::println("Failed to export {} as code.", path);
            }
            return success;
        }
    }
    std::println("No exporter found for {}.", path);
    return false;
}

int main(int argc, char *argv[])
{
    // Have to create window to load/export data.
    SetTraceLogLevel(TraceLogLevel::LOG_ERROR);
    SetConfigFlags(ConfigFlags::FLAG_WINDOW_HIDDEN);
    InitWindow(1, 1, "assex");

    for (int i = 1; i < argc; i++)
    {
        ExportFileAsCode(argv[i]);
    }
}