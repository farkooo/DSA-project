#pragma once
#include <string>
#include "Event.h"
#include "ProductCatalogue.h"

using namespace std;

bool handleProductEvent(ProductCatalogue& catalogue, const Event* event, string& outLog);