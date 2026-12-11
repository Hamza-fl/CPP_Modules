# CPP_Modules

Solutions for the **42 C++ Modules** — the full path from the first `std::cout`
to templates, STL containers, and exception-safe design.

Every exercise is a self-contained directory with its own `Makefile`, written
in **C++98** (`-Wall -Wextra -Werror -std=c++98`).

## Modules

| Module | Topic | Exercises |
| --- | --- | --- |
| `Module_00` | Basics of C++ | `megaphone`, `PhoneBook`, `Account` |
| `Module_01` | Memory, references, pointers | Zombies, `zombieHorde`, references, `HumanA/B`, `Harl` |
| `Module_02` | Orthodox Canonical Form & operators | `Fixed`, stream output, comparisons, BSP |
| `Module_03` | Inheritance | `ClapTrap`, `ScavTrap`, `FragTrap`, `DiamondTrap` |
| `Module_04` | Polymorphism | `Animal`/`Cat`/`Dog`, `Brain` (deep copy) |
| `cpp05` | Exceptions & abstract classes | `Bureaucrat`, `Form`/`AForm`, `Intern` |
| `cpp06` | Casts & type identification | `ScalarConverter`, `Serializer`, `Base` (RTTI) |
| `cpp07` | Templates | `whatever`, `iter`, `Array` |
| `cpp08` | Template containers | `easyfind`, `Span`, `MutantStack` |
| `cpp09` | STL algorithms | `BitcoinExchange`, `RPN`, `PmergeMe` |

### Highlights

- **Module_00** — `megaphone` (string manipulation), a `PhoneBook` with a
  fixed 8-contact rollover, and the `Account` bank ledger with its test driver.
- **Module_02** — a complete `Fixed` point class: Orthodox Canonical Form,
  conversion operators, `<<` overload, comparisons, arithmetic, and a BSP
  point-in-triangle test using `Point`/`Fixed`.
- **Module_03** — the full trap hierarchy, ending in `DiamondTrap` with the
  virtual-inheritance diamond resolved.
- **Module_04** — deep-copy `Brain` so cats and dogs stop sharing one brain,
  plus the classic `WrongAnimal` counter-example.
- **cpp05** — exception-driven `Bureaucrat` grades, an abstract `AForm`, the
  three concrete forms, and an `Intern` factory.
- **cpp06** — `ScalarConverter` (char/int/float/double parsing with special
  values), `Serializer` (pointer ⇄ `uintptr_t`), and `Base` using `dynamic_cast`.
- **cpp07** — `whatever` (`swap`/`min`/`max`), `iter`, and a bounds-checked
  `Array<T>` implemented with a `.tpp`.
- **cpp08** — `easyfind` on any sequence, `Span` with nearest-neighbour
  distance, `MutantStack` exposing real iterators over `std::stack`.
- **cpp09** — `BitcoinExchange` (CSV database + date validation with leap
  years), `RPN` (Reverse Polish Notation evaluator), and `PmergeMe`
  (Ford–Johnson merge-insert sort on both `std::vector` and `std::deque`,
  with timing).

## Requirements

- `c++` / `g++` / `clang++`
- `make`

## Build & run

Each exercise builds on its own:

```sh
cd cpp09/ex01
make          # builds the binary
./RPN "3 4 + 2 *"
make clean    # remove object files
make fclean   # remove objects and binary
make re       # full rebuild
```

Or build an entire module:

```sh
for ex in Module_01/ex*; do (cd "$ex" && make); done
```

> `cpp09/ex00` expects the 42-provided `data.csv` in the working directory:
> `./btc input.txt`.

## Project layout

```
CPP_Modules/
├── Module_00/ … Module_04/   # basics → inheritance → polymorphism
├── cpp05/ … cpp09/           # exceptions → templates → STL
│   └── exNN/
│       ├── Makefile
│       ├── *.hpp / *.tpp     # declarations and template definitions
│       └── *.cpp             # implementation + main.cpp
└── README.md
```

## Conventions

- C++98 only — no C++11 features (`nullptr`, `auto`, move semantics, …)
- Rule of Three/Five where owning resources are involved (`Fixed`, `Brain`,
  `Account`, `Span`, …)
- Header guards (`#ifndef … #endif`), no header-only `.cpp`
- Each `main.cpp` is a small demo of the exercised behaviour

## Author

**Hamza Falati** ([@Hamza-fl](https://github.com/Hamza-fl))
