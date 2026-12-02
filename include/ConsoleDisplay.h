#pragma once

#include "Grid.h"
#include "IDisplay.h"
#include "GridExporter.h"

class ConsoleDisplay : public IDisplay {
private:
    GridExporter exporter;
public:
    explicit ConsoleDisplay(const std::string& inputPath);
    ~ConsoleDisplay() = default;

    void render(const Grid& grid, int iteration) override;
    bool isOpen() const override;

    const std::filesystem::path& getOutputDir() const { return exporter.getOutputDir(); }
};