#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>
#endif //RESOURCE_H

/**
 * @brief Implement Abstract base class for resources used in
 */
class Resource {
public:
    /**
     * @brief Enumeration defining the type of resource
     */
    enum class Type {
        Consumable,
        Usable
    };

protected:
    std::string name; ///< Unique name of the resource
    bool isAvailable; ///< Indicates weather the resource is currently available for allocation
    Type resourceType; ///< Specifies the type of resource (Consumable or Usable)

public:
    /**
     * @brief Constructor for the Resource class
     * @param name Uniquefet
     * @param type
     */
    Resource(std::string name, Type type);

    virtual ~Resource() = default;

    [[nodiscard]] std::string getName() const;

    [[nodiscard]] virtual bool isResourceAvailable() const = 0;

    virtual void allocate() = 0;

    virtual void release() = 0;

    virtual void use() const = 0;

    [[nodiscard]] Type getResourceType() const;
};
#endif
