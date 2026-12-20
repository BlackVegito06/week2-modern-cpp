#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

struct InventoryItem {
    std::string name;
    int quantity = 0;
    double price = 0.0;

    double total_value() const {
        return static_cast<double>(quantity) * price;
    }
};

class Inventory {
public:
    void add_item(std::string name, int quantity, double price) {
        if (name.empty()) {
            return;
        }
        items_.push_back(InventoryItem{std::move(name), quantity, price});
    }

    void restock_item(std::string_view name, int extra_quantity) {
        for (auto& item : items_) {
            if (item.name == name) {
                item.quantity += extra_quantity;
                return;
            }
        }
    }

    double compute_total_value() const {
        double total = 0.0;
        for (const auto& item : items_) {
            total += item.total_value();
        }
        return total;
    }

    void print_report(std::ostream& out) const {
        out << "=== Warehouse Inventory Report ===\n";
        std::size_t index = 1;
        for (const auto& item : items_) {
            out << index << ". " << item.name
                << " | Qty: " << item.quantity
                << " | Unit: $" << item.price
                << " | Total: $" << item.total_value() << "\n";
            ++index;
        }
        out << "Total Items Tracked: " << items_.size() << "\n";
        out << "Grand Inventory Value: $" << compute_total_value() << "\n";
    }

private:
    std::vector<InventoryItem> items_;
};

int main() {
    Inventory warehouse;

    warehouse.add_item("Mechanical Keyboard", 15, 89.50);
    warehouse.add_item("Wireless Mouse", 30, 45.00);
    warehouse.add_item("USB-C Hub", 20, 32.25);
    warehouse.add_item("27-inch Monitor", 8, 299.99);

    warehouse.restock_item("Wireless Mouse", 10);
    warehouse.restock_item("27-inch Monitor", 2);

    warehouse.print_report(std::cout);

    return 0;
}
