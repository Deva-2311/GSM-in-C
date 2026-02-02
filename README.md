# Grocery Store Stock Management System (C Language)

#### Video Demo:  [https://youtu.be/OY4DAEYcmag]

---

## Description

The Grocery Store Stock Management System is a console-based application developed using the C programming language. The main objective of this project is to efficiently manage grocery store inventory by allowing users to add, view, search, update, and delete product records. This system is designed to simulate a real-world inventory management scenario while demonstrating fundamental concepts of data structures, file handling, and input validation in C.

Traditional manual inventory management can be time-consuming and error-prone. This project automates the process by maintaining structured records for each product and ensuring data persistence across program executions. The application is menu-driven and user-friendly, making it suitable for small grocery stores or as an academic demonstration project.

---

## Key Features

The project supports the following major functionalities:

1. **Add Product**
   - Allows the user to add one or multiple products at a time.
   - Each product includes:
     - Product ID (unique)
     - Product Name
     - Category
     - Price
     - Quantity
     - Expiry Date (DD/MM/YYYY format)
   - The program validates all inputs and prevents duplicate product IDs.

2. **Display Products**
   - Displays all available products in a clean tabular format.
   - Shows ID, name, category, price, quantity, and expiry date.

3. **Search Product**
   - Searches for a product using its unique product ID.
   - Displays full details if the product exists.

4. **Update Product**
   - Allows selective updating of product details.
   - Users can keep existing values by pressing Enter or entering zero where applicable.

5. **Delete Product**
   - Removes a product completely from the inventory.
   - Updates both memory and file storage.

6. **Persistent Storage**
   - All data is saved to a file named `products.txt`.
   - Data is automatically loaded when the program starts and saved after every modification.

---

## Data Structure Used

This project uses a **Doubly Linked List** to store product records dynamically. Each node represents a product and contains pointers to both the previous and next nodes. The doubly linked list was chosen because:

- It allows efficient insertion and deletion of nodes.
- It supports bidirectional traversal.
- It avoids the fixed size limitation of arrays.

The head pointer always points to the first product in the list.

---

## File Handling

File handling is implemented to ensure data persistence. The application uses a text file (`products.txt`) where each product is stored in the following format:

ID|Name|Category|Price|Quantity|ExpiryDate


### File Operations:
- **Loading Data**: On program startup, all existing product records are read from the file and loaded into the linked list.
- **Saving Data**: After adding, updating, or deleting any product, the entire linked list is written back to the file.

This ensures that no data is lost when the program exits.

---

## Input Validation

Strong input validation is a key part of this project:

- Product ID must be unique.
- Product name and category must contain alphabetic characters.
- Price must be greater than zero.
- Quantity cannot be negative.
- Expiry date must follow the `DD/MM/YYYY` format.

These checks prevent invalid or corrupted data from entering the system.

---

## Files in the Project

### 1. `main.c`
This is the main source file that contains:
- Structure definition for the Product
- Validation functions
- File handling functions
- Core inventory operations (add, display, search, update, delete)
- Menu-driven main function

### 2. `products.txt`
This file stores all product records permanently. It is automatically created and updated by the program.

### 3. `README.md`
This documentation file explains the project, its features, design choices, and usage.

---

## Design Decisions

Several design choices were made during development:

- **Doubly Linked List** was chosen over arrays for flexibility and dynamic memory usage.
- **Text file storage** was preferred over binary files for readability and ease of debugging.
- **Menu-driven interface** was implemented for simplicity and user-friendliness.
- **Validation functions** were separated to improve code readability and maintainability.

These decisions ensure that the program remains modular, scalable, and easy to understand.

---

## Conclusion

The Grocery Store Stock Management System successfully demonstrates the practical use of data structures, file handling, and validation techniques in C. It provides a realistic solution for inventory management while reinforcing core programming concepts.

This project is suitable for academic submissions, especially for courses focused on C programming, data structures, or system design. Future improvements could include sorting products, role-based access, or a graphical user interface.

---

Thank you for reviewing this project!
