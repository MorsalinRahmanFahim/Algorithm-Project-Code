# Algorithm-Project-Code
# E-Commerce and Shopping Management System

A console-based mini e-commerce program written in **C++17**. It has an admin panel to manage products and a customer panel to browse, search, sort, and buy products. Binary search and quick sort are written by hand, without library functions.

Course project at Daffodil International University, Department of CSE.

## Features

**Admin Panel (password protected)**
- Add, view, update, and delete products
- Clear the whole inventory (with confirmation)

**Customer Panel**
- Browse products that are in stock
- Search a product by ID using **binary search**
- Sort products by price (low to high or high to low) using **quick sort**
- Add items to a cart, view the cart, and check out
- Stock check, purchase invoice, and automatic stock update

**Algorithm Comparison**
- Shows how many comparisons **linear search** and **binary search** need for the same product ID

**Other**
- Products are saved in `products.txt` and loaded when the program starts
- Corrupted or duplicate records in the file are skipped
- All user input is validated

## Requirements

- A C++17 compiler. GCC (g++) is recommended because the code uses `<bits/stdc++.h>`
- Windows, Linux, or macOS

## Build and Run

```bash
g++ -std=c++17 -o shop e_commerce_and_shopping_management_system.cpp
./shop
```

On Windows:

```bash
shop.exe
```

The file `products.txt` is created automatically in the same folder after you add a product.

## Admin Password

The default admin password is:

```
admin123
```

It is stored in the `ADMIN_PASSWORD` constant in the source code. Change it before real use.

## How to Use

1. Start the program. The main menu opens.
2. Choose **Admin Panel**, enter the password, and add some products.
3. Go back and choose **Customer Panel** to browse, search, sort, and buy.
4. Choose **Algorithm Comparison** to compare linear search and binary search.
5. Choose **Exit** to save and close.

### Main Menu

```
1. Customer Panel
2. Admin Panel
3. Algorithm Comparison (Searching)
4. Exit
```

### Sample Checkout

```
Product                       Qty       Price    Subtotal
Wireless Mouse                  3      850.00     2550.00
Mechanical Keyboard             2     3200.00     6400.00
Total: 8950.00

========== PURCHASE INVOICE ==========
Wireless Mouse x 3 = 2550.00
Mechanical Keyboard x 2 = 6400.00
TOTAL: 8950.00
Purchase successful. Stock updated.
```

## Data File Format

Each product is saved on one line in `products.txt`:

```
ID|Name|Price|Stock
101|Wireless Mouse|850.00|25
```

The `|` symbol separates the fields, so product names cannot contain it.

## Data Structures and Algorithms

| Item | Used for |
|------|----------|
| `vector<Product>` | Product inventory |
| `vector<CartItem>` | Shopping cart (product ID and quantity) |
| Text file | Saving and loading products |
| Linear search | Find a product in unsorted data |
| Quick sort | Sort a copy of the inventory by ID or price |
| Binary search | Find a product ID in a list sorted by ID |

### Complexity

| Function | Time |
|----------|------|
| `linearSearch()` | O(n) |
| `binarySearch()` | O(log n) |
| `quickSort()` | O(n log n) average, O(n²) worst |
| `loadProducts()` | O(n²) (duplicate ID check) |
| `saveProducts()` | O(n) |

Binary search needs sorted data. So the program sorts a **copy** of the inventory by ID first. The real inventory keeps its order.

## Project Structure

```
.
├── e_commerce_and_shopping_management_system.cpp   # Full source code
├── products.txt                                    # Created at run time
└── README.md
```

## Limitations

- The product file is plain text and is not encrypted
- One fixed admin password in the source code, and no customer accounts
- Binary search sorts a copy for every search, so one search costs O(n log n) on average
- Quick sort uses the last element as pivot, so already sorted data gives O(n²)
- The cart is not saved and there is no order history

## Future Work

- Use a database such as SQLite
- Keep the inventory sorted by ID, or use a hash table
- Better pivot choice for quick sort
- User accounts with hashed passwords
- Categories, name search, discounts, and order history
- GUI or web interface

## Team

| Name | ID |
|------|----|
| Md. Mostofa Hossain | 253-15-129 |
| Md. Morsalin Rahman Fahim | 253-15-152 |
| Gourab Biswas Antu | 253-15-215 |
| Malay Barai | 253-15-252 |
| Ayan Mojumder | 253-15-158 |

