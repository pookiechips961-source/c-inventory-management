# Fast Food Inventory Manager

A minimal command-line inventory management tool written in C. Designed for small fast food operations to track stock items, quantities, and prices with flat-file persistence.

---

## Requirements

- GCC or any C99-compatible compiler
- Linux or macOS

## Build

```
gcc -o inventory main.c
```

## Usage

```
./inventory
```

The program expects `inventory.csv` to be present in the working directory. On first run, create the file manually or let the add command populate it.

```
(S)how All \ (A)dd \ (U)pdate \ (F)ind \ (Q)uit :
```

| Command | Description                                      |
|---------|--------------------------------------------------|
| S       | Print the full inventory table                   |
| A       | Add a new product by name, quantity, and price   |
| U       | Adjust the quantity of an existing item by ID    |
| F       | Look up a single item by ID                      |
| Q       | Quit                                             |

---

## Data Storage

Inventory is persisted in a plain CSV file with no header row:

```
ItemName,Quantity,Price
Burger,50,120
French Fries,80,60
```

Item IDs are assigned sequentially from 101 at load time and are not stored in the file. Prices and quantities are whole integers. Items reduced to zero quantity are dropped from the file on the next write.

---

## Limitations

- Maximum 100 items
- Item names are capped at 49 characters
- No decimal pricing
- Uses `system("clear")` which may not behave correctly on Windows

---

## License

MIT
