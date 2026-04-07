#ifndef EXECUTABLE_H
#define EXECUTABLE_H
#include "Resource.h"
#include <string>
#include <vector>
#include <memory>

class Executable {
protected:
    std::string name;
    std::string description;
    std::vector<std::string> requiredResourceNames;
    int durationInUnits;
    std::vector<Resource *> assignedResources;

public:
    Executable(
        const std::string &name,
        std::string description,
        const std::vector<std::string> &requiredResourceNames,
        int durationInUnits);

    virtual ~Executable() = default;

    [[nodiscard]] std::string getName() const;

    [[nodiscard]] const std::vector<std::string> &getRequiredResourceNames() const;

    [[nodiscard]] int getDurationInUnits() const;

    void assignResources(const std::vector<std::unique_ptr<Resource> > &resourcePool);

    void releaseResources();

    virtual void execute() const = 0;

    [[nodiscard]] bool canExecute(const std::vector<std::unique_ptr<Resource> > &resourcePool) const;
};
#endif //EXECUTABLE_H
