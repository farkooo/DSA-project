#include "ProductEventHandler.h"
#include "EventTypes.h"

using namespace std;

bool handleProductEvent(ProductCatalogue& catalogue, const Event* event, string& outLog) {
    if (event == nullptr) {
        return false;
    }

    string t = "[t=" + to_string(event->getTimestamp()) + "] ";

    switch (event->getType()) {
    case EventType::AddProduct: {
        const AddProductEvent* e = static_cast<const AddProductEvent*>(event);
        if (catalogue.findById(e->getProductId()) != nullptr) {
            outLog = t + "ADD " + to_string(e->getProductId()) + " -> REJECTED (duplicate ID)";
            return false;
        }
        if (!catalogue.addProduct(e->getProductId(), e->getName(), e->getCategory(), e->getUnitPrice(), e->getStock())) {
            outLog = t + "ADD " + to_string(e->getProductId()) + " -> REJECTED (invalid price or stock)";
            return false;
        }
        outLog = t + "ADD " + to_string(e->getProductId()) + " " + e->getName() + " -> OK";
        return true;
    }
    case EventType::DeleteProduct: {
        const DeleteProductEvent* e = static_cast<const DeleteProductEvent*>(event);
        if (!catalogue.removeById(e->getProductId())) {
            outLog = t + "DELETE " + to_string(e->getProductId()) + " -> REJECTED (missing product ID)";
            return false;
        }
        outLog = t + "DELETE " + to_string(e->getProductId()) + " -> OK";
        return true;
    }
    case EventType::UpdateProduct: {
        const UpdateProductEvent* e = static_cast<const UpdateProductEvent*>(event);
        if (e->getUnitPrice() <= 0 || e->getStock() < 0) {
            outLog = t + "UPDATE " + to_string(e->getProductId()) + " -> REJECTED (invalid price or stock)";
            return false;
        }
        if (!catalogue.updatePriceAndStock(e->getProductId(), e->getUnitPrice(), e->getStock())) {
            outLog = t + "UPDATE " + to_string(e->getProductId()) + " -> REJECTED (missing product ID)";
            return false;
        }
        outLog = t + "UPDATE " + to_string(e->getProductId())
            + " price=" + to_string(e->getUnitPrice())
            + " stock=" + to_string(e->getStock()) + " -> OK";
        return true;
    }
    case EventType::Restock: {
        const RestockEvent* e = static_cast<const RestockEvent*>(event);
        if (e->getQuantity() <= 0) {
            outLog = t + "RESTOCK " + to_string(e->getProductId()) + " -> REJECTED (invalid restock amount)";
            return false;
        }
        if (catalogue.findById(e->getProductId()) == nullptr) {
            outLog = t + "RESTOCK " + to_string(e->getProductId()) + " -> REJECTED (missing product ID)";
            return false;
        }
        if (!catalogue.restock(e->getProductId(), e->getQuantity())) {
            outLog = t + "RESTOCK " + to_string(e->getProductId()) + " -> REJECTED (stock overflow)";
            return false;
        }
        Product* p = catalogue.findById(e->getProductId());
        outLog = t + "RESTOCK " + to_string(e->getProductId())
            + " +" + to_string(e->getQuantity())
            + " -> OK (stock " + to_string(p->getStock()) + ")";
        return true;
    }
    case EventType::FindById: {
        const FindByIdEvent* e = static_cast<const FindByIdEvent*>(event);
        Product* p = catalogue.findById(e->getProductId());
        if (p == nullptr) {
            outLog = t + "FIND " + to_string(e->getProductId()) + " -> not found";
            return false;
        }
        outLog = t + "FIND " + to_string(p->getId()) + " " + p->getName()
            + " price=" + to_string(p->getUnitPrice())
            + " stock=" + to_string(p->getStock());
        return true;
    }
    case EventType::FindByName: {
        const FindByNameEvent* e = static_cast<const FindByNameEvent*>(event);
        Product* p = catalogue.findByExactName(e->getName());
        if (p == nullptr) {
            outLog = t + "FIND " + e->getName() + " -> not found";
            return false;
        }
        outLog = t + "FIND " + to_string(p->getId()) + " " + p->getName()
            + " price=" + to_string(p->getUnitPrice())
            + " stock=" + to_string(p->getStock());
        return true;
    }
    case EventType::Sort: {
        const SortEvent* e = static_cast<const SortEvent*>(event);
        char key = e->getKey();
        char order = e->getOrder();
        if ((key != 'P' && key != 'S') || (order != 'A' && order != 'D')) {
            outLog = t + "SORT -> REJECTED (invalid sort key or order)";
            return false;
        }

        int count = 0;
        Product** view = catalogue.createSortedView(key, order, count);

        outLog = "--- Sort Report (t=" + to_string(e->getTimestamp()) + "): "
            + string(key == 'P' ? "price" : "stock") + ", "
            + string(order == 'A' ? "ascending" : "descending") + " ---\n";

        for (int i = 0; i < count; i++) {
            outLog += to_string(view[i]->getId()) + " " + view[i]->getName() + " "
                + to_string(view[i]->getUnitPrice()) + " "
                + to_string(view[i]->getStock()) + "\n";
        }

        delete[] view;
        return true;
    }
    default:
        outLog = t + "Unknown product event -> REJECTED";
        return false;
    }
}