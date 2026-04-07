#include "Executable.h"
#include <stdexcept>
#include <algorithm>
#include <iostream>

Executable::Executable(
    const std::string &name,
    std::string description,
    const std::vector<std::string> &requiredResourceNames,
    const int durationInUnits)
        : name(name), description(std::move(description)),
requiredResourceNames(requiredResourceNames),
durationInUnits(durationInUnits) {
    if (name.empty()) throw std::invalid_argument("Executable name cannot be empty");
    if (durationInUnits <= 0) throw std::invalid_argument(
        "Duration for '" + name + "' must be greater than 0");
}

std::string Executable::getName() const { return name; }

int Executable::getDurationInUnits() const { return durationInUnits; }

void Executable::assignResources(
    const std::vector<std::unique_ptr<Resource>>& resourcePool) {
    assignedResources.clear();

    for (const auto &resourceName : requiredResourceNames) {
        bool found = false;
        for (auto &resource : resourcePool) {
            if (resource->getName() == resourceName && resource->isAvailableForUse()) {
                resource->allocate();
                assignedResources.push_back(resource.get());
                found = true;
                break;
            }
        }
        if (!found) {
            releaseResources();
            throw std::runtime_error("Resource '" + resourceName + "' not available for '" + name + "'.");
        }
    }
}

void Executable::releaseResources() {
    for (auto *resource : assignedResources) {
        try {
            resource->release();
        } catch (const std::exception &e) {
            std::cerr << "Warning: Failed to release resource '" << resource->getName()
            << "' in '" << name << "': " << e.what() << std::endl;
        }
    }
    assignedResources.clear();
}

bool Executable::canExecute(const std::vector<std::unique_ptr<Resource>>& resourcePool) const {
    if (requiredResourceNames.empty()) {
        std::cout << "No resources required for " << name << std::endl;
        return true;
    }
    for (const auto &resourceName : requiredResourceNames) {
        if (std::ranges::none_of(resourcePool,
            [&resourceName](const std::unique_ptr<Resource> &resource) {
                return resource->getName() == resourceName && resource->isAvailableForUse();
            })) {
            return false;
        }
    }
    return true;
}