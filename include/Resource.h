#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>

/**
 * @brief Abstract base class for resources used in executable tasks and processes
 *
 *
 */
class Resource {
public:
    /// @brief Enumeration defining the type of resource.
    enum class Type { Consumable, Usable };
protected:
    std::string name;   ///< Unique name of the resource.
    bool isAvailable;   ///< Indicates whether the resource is available for use.
    Type resourceType;  ///< Specifies the type of resource (Consumable or Usable).
public:
    /**
     * @brief Constructor for the Resource class.
     * @param name Unique name of the resource.
     * @param type Type of the resource (Consumable or Usable).
     */
    Resource(std::string name, Type type);
    virtual ~Resource() = default;

    /**
     * @brief Retrieves the name of the resource
     * @return The name of the resource.
     */
    [[nodiscard]] std::string getName() const;

    [[nodiscard]] virtual bool isAvailableForUse() const = 0;

    virtual void allocate() = 0;

    virtual void release() = 0;

    virtual void use() const = 0;

    [[nodiscard]] Type getResourceType() const;
};
#endif //RESOURCE_H