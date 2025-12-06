// task-4-fixed.cpp
#include <string>
#include <iostream>
#include <utility>
#include <vector>
#include <memory>
#include <limits>

class Item
{
private:
    std::string name;
    int quantity;
    float price;

public:
    Item(std::string name, int quantity, float price)
        : name{std::move(name)}, quantity{quantity}, price{price} {}

    const std::string &get_name() const { return name; }
    int get_quantity() const { return quantity; }
    void set_quantity(int new_quantity) { quantity = new_quantity; }
    float get_price() const { return price; }

    bool is_match(const std::string &other) const
    {
        return name == other;
    }
};

class Inventory
{
private:
    std::vector<std::unique_ptr<Item>> items;
    float total_money;
    // helper to safely read a line (consumes pending newline)
    static void safe_ignore_line()
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    static void display_data(const Item &item)
    {
        std::cout << "\nItem name: " << item.get_name();
        std::cout << "\nQuantity: " << item.get_quantity();
        std::cout << "\nPrice: " << item.get_price();
    }

public:
    Inventory() : items(), total_money{0.0f} {}

    void add_item()
    {
        std::string name;
        int quantity = 0;
        float price = 0.0f;

        // consume leftover newline before getline
        safe_ignore_line();
        std::cout << "\nEnter item name: ";
        std::getline(std::cin, name);
        if (name.empty())
        {
            std::cout << "Item name cannot be empty.\n";
            return;
        }

        std::cout << "Enter quantity: ";
        if (!(std::cin >> quantity) || quantity < 0)
        {
            std::cout << "Invalid quantity.\n";
            std::cin.clear();
            safe_ignore_line();
            return;
        }

        std::cout << "Enter price: ";
        if (!(std::cin >> price) || price < 0.0f)
        {
            std::cout << "Invalid price.\n";
            std::cin.clear();
            safe_ignore_line();
            return;
        }

        // If an item with same name exists, increase its quantity instead of duplicating
        for (auto &it : items)
        {
            if (it->is_match(name))
            {
                it->set_quantity(it->get_quantity() + quantity);
                std::cout << "\nUpdated existing item quantity.\n";
                return;
            }
        }

        items.push_back(std::make_unique<Item>(name, quantity, price));
        std::cout << "\nItem added to inventory.\n";
    }

    void sell_item()
    {
        std::string item_to_check;
        safe_ignore_line();
        std::cout << "\nEnter item name: ";
        std::getline(std::cin, item_to_check);

        for (size_t i = 0; i < items.size(); ++i)
        {
            if (items[i] && items[i]->is_match(item_to_check))
            {
                remove_item(static_cast<int>(i));
                return;
            }
        }
        std::cout << "\nThis item is not in your Inventory\n";
    }

    void remove_item(int item_index)
    {
        if (item_index < 0 || static_cast<size_t>(item_index) >= items.size())
        {
            std::cout << "\nInvalid item index.\n";
            return;
        }

        int input_quantity = 0;
        Item *item = items[item_index].get();

        std::cout << "\nEnter number of items to sell: ";
        if (!(std::cin >> input_quantity) || input_quantity < 0)
        {
            std::cout << "\nInvalid quantity entered.\n";
            std::cin.clear();
            safe_ignore_line();
            return;
        }

        int quantity = item->get_quantity();
        if (input_quantity <= quantity)
        {
            float price = item->get_price();
            float money_earned = price * input_quantity;
            item->set_quantity(quantity - input_quantity);
            std::cout << "\nItems sold";
            std::cout << "\nMoney received: " << money_earned << "\n";
            total_money += money_earned;

            // If quantity has reached zero, remove the item entirely from inventory
            if (item->get_quantity() == 0)
            {
                // erase from vector (this will free memory due to unique_ptr)
                items.erase(items.begin() + item_index);
                std::cout << "Item quantity is 0 — item removed from inventory.\n";
            }
        }
        else
        {
            std::cout << "\nCannot sell more items than you have.\n";
        }
    }

    void list_items() const
    {
        if (items.empty())
        {
            std::cout << "\nInventory empty.\n";
            return;
        }

        for (const auto &it : items)
        {
            if (it)
            {
                display_data(*it);
                std::cout << "\n";
            }
        }
        std::cout << "\nTotal money earned: " << total_money << "\n";
    }
};

// no need to modify anything here
int main()
{
    int choice;
    Inventory inventory_system;
    std::cout << "Welcome to the inventory!";

    while (1)
    {
        std::cout << "\n\nMENU\n"
                  << "1. Add new item\n"
                  << "2. Sell item\n"
                  << "3. List items\n"
                  << "4. Exit\n\n"
                  << "Enter your choice: ";
        if (!(std::cin >> choice))
        {
            std::cout << "\nInvalid input. Try again.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            inventory_system.add_item();
            break;

        case 2:
            inventory_system.sell_item();
            break;

        case 3:
            inventory_system.list_items();
            break;

        case 4:
            return 0;

        default:
            std::cout << "\nInvalid choice entered\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }
}
