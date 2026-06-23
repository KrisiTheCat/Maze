#include "ObjectFactory.h"
#include "Wall.h"
#include "Empty.h"
#include "Key.h"
#include "Smoke.h"
#include "Portal.h"

std::unique_ptr<Object> ObjectFactory::create(char tile) {
    switch (tile) {
        case '1': return std::make_unique<Wall>();
        case 'K': return std::make_unique<Key>();
        case 'M': return std::make_unique<Smoke>();
        case 'X': return std::make_unique<Portal>();
        default:  return std::make_unique<Empty>();
    }
}
