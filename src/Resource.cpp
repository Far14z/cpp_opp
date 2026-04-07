#include "Resource.h"

Resource::Resource(std::string name, const Type type) : name(std::move(name)), resourceType(type), isAvailable(true) {}

std::string Resource::getName() const {
    return name;
}

Resource::Type Resource::getResourceType() const {
    return resourceType;
}