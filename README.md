# Smart Supermarket DSA System

A professional console-based **C++ Supermarket Management System** built using core **Data Structures and Algorithms** concepts including Binary Search Tree, Linked Lists, Searching, Sorting, Recursion, and File Handling.

This project demonstrates how fundamental DSA concepts can be applied to solve a real-world inventory and shopping management problem.

---

## Project Overview

**Smart Supermarket DSA System** is a menu-driven C++ application designed for both administrators and customers.

The system allows administrators to manage supermarket inventory, generate product codes automatically, add/edit/delete products, apply discounts, monitor stock levels, and generate sales reports.

Customers can register, login, browse products, add multiple items to cart, place orders, view order history, and add unavailable products to their wishlist.

This project was developed to practically demonstrate DSA concepts in a real-world supermarket scenario instead of using isolated textbook examples. Because apparently products, carts, and orders are more interesting than printing “Hello World” for the 900th time.

---

## Key Highlights

- Console-based C++ application
- Auto-generated product codes
- Admin and customer login system
- Product inventory handled using Binary Search Tree
- Cart and order history handled using Linked Lists
- Multiple product addition and deletion flow
- Wishlist support for unavailable products
- Safe input validation to prevent program crashes
- File handling for persistent storage
- Sales report and inventory analytics
- Clean and user-friendly console interface

---

## Features

### Admin Features

- Admin login system
- Auto-generate unique product codes
- Add multiple products continuously
- Edit existing product details
- Delete multiple products continuously
- View complete product inventory
- Search products by name
- Search products by price range
- Sort products by name, price, or stock
- Apply discounts to:
  - Specific product
  - Product category
  - All products
- View low-stock alerts
- View inventory analytics
- Generate sales report

---

### Customer Features

- Customer registration
- Customer login
- Browse available products
- Search products
- Add multiple items to cart
- View cart with subtotal and total bill
- Modify cart quantity
- Place order with confirmation
- View order history
- Earn loyalty points
- Add out-of-stock products to wishlist
- View wishlist

---

## DSA Concepts Used

| DSA Concept | Implementation |
|---|---|
| Binary Search Tree | Product inventory insertion, searching, and deletion |
| Linked List | Shopping cart, customer records, and order history |
| Recursion | BST traversal, product saving, and memory cleanup |
| Searching | Product search by code, name, and price range |
| Sorting | Sorting products by name, price, and stock |
| File Handling | Products, customers, orders, wishlist, logs, and sales data |
| Dynamic Memory | Runtime creation and deletion of product, cart, and order nodes |

---

## Tech Stack

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| STL Vector | Temporary product collection for sorting/display |
| File Handling | Data persistence |
| Console UI | User interaction |
| DSA | Core project logic |

---

## Screenshots

### Main Menu

![Main Menu](screenshots/main-menu.png)

---

### Admin Panel

![Admin Panel](screenshots/admin-panel.png)

---

### Add Product with Auto-Generated Code

![Add Product](screenshots/add-product.png)

---

### Product Inventory List

![Product List](screenshots/product-list.png)

---

### Customer Panel

![Customer Panel](screenshots/customer-panel.png)

---

### Shopping Cart

![Cart View](screenshots/cart-view.png)

---

### Order Confirmation

![Order Confirmation](screenshots/order-confirmation.png)

---

### Wishlist

![Wishlist](screenshots/wishlist.png)

---

## Project Structure

```text
Smart-Supermarket-DSA-System/
│
├── main.cpp
├── README.md
│
├── screenshots/
│   ├── main-menu.png
│   ├── admin-panel.png
│   ├── add-product.png
│   ├── product-list.png
│   ├── customer-panel.png
│   ├── cart-view.png
│   ├── order-confirmation.png
│   └── wishlist.png
│
├── data/
│   ├── products.txt
│   ├── sales.txt
│   ├── admin.txt
│   ├── customers/
│   └── orders/
│
└── logs/
    ├── product_log.txt
    └── promotion_log.txt