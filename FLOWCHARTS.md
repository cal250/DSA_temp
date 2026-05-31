# Mermaid Flowcharts — Rwanda Infrastructure Manager

Copy any block below into [Mermaid Live Editor](https://mermaid.live) to render the flowchart.

---

## 1. Main Program Flow

```mermaid
flowchart TD
    A([Start]) --> B[Initialize InfrastructureManager]
    B --> C[Display welcome message]
    C --> D[Display main menu]
    D --> E{Read user choice}
    E -->|Invalid input| D
    E -->|1| F[Add new cities]
    E -->|2| G[Add road between cities]
    E -->|3| H[Add road budget]
    E -->|4| I[Edit city name]
    E -->|5| J[Search city by index]
    E -->|6| K[Display cities]
    E -->|7| L[Display road matrix]
    E -->|8| M[Display all data + budget matrix]
    E -->|9| N[Save files and exit]
    E -->|Other| O[Show invalid choice]
    F --> P[Save cities.txt & roads.txt]
    G --> P
    H --> P
    I --> P
    J --> D
    K --> D
    L --> D
    M --> D
    O --> D
    P --> D
    N --> Q([End])
```

---

## 2. Add New Cities (Menu 1)

```mermaid
flowchart TD
    A([Menu 1 selected]) --> B[Read number of cities to add]
    B --> C{count > 0 and room available?}
    C -->|No| D[Show error message]
    C -->|Yes| E[Initialize loop i = 0]
    E --> F{i < count?}
    F -->|No| G([Return to menu])
    F -->|Yes| H[Prompt for city name]
    H --> I{Name already exists?}
    I -->|Yes| J[Skip duplicate, show message]
    I -->|No| K[Assign next index, store name]
    J --> L[i++]
    K --> L
    L --> F
    D --> G
```

---

## 3. Add Road Between Cities (Menu 2)

```mermaid
flowchart TD
    A([Menu 2 selected]) --> B[Read first city name]
    B --> C[Read second city name]
    C --> D{Both cities found?}
    D -->|No| E[Show city not found error]
    D -->|Yes| F{Same city?}
    F -->|Yes| G[Show self-road error]
    F -->|No| H[Set roadMatrix A,B = 1]
    H --> I[Set roadMatrix B,A = 1]
    I --> J[Show success message]
    E --> K([Return to menu])
    G --> K
    J --> K
```

---

## 4. Add Road Budget (Menu 3)

```mermaid
flowchart TD
    A([Menu 3 selected]) --> B[Read first city name]
    B --> C[Read second city name]
    C --> D[Read budget value]
    D --> E{Both cities found?}
    E -->|No| F[Show city not found error]
    E -->|Yes| G{Road exists between cities?}
    G -->|No| H[Show: add road first]
    G -->|Yes| I{Budget >= 0?}
    I -->|No| J[Show invalid budget error]
    I -->|Yes| K[Update budgetMatrix both directions]
    K --> L[Update roads.txt record list]
    L --> M[Show success message]
    F --> N([Return to menu])
    H --> N
    J --> N
    M --> N
```

---

## 5. Edit City (Menu 4)

```mermaid
flowchart TD
    A([Menu 4 selected]) --> B[Read city index]
    B --> C{Index valid 1..cityCount?}
    C -->|No| D[Show invalid index error]
    C -->|Yes| E[Read new city name]
    E --> F{Name used by another city?}
    F -->|Yes| G[Show duplicate name error]
    F -->|No| H[Update cityNames index]
    H --> I[Update road record labels]
    I --> J[Show success message]
    D --> K([Return to menu])
    G --> K
    J --> K
```

---

## 6. Display Recorded Data (Menu 8)

```mermaid
flowchart TD
    A([Menu 8 selected]) --> B{cityCount > 0?}
    B -->|No| C[Show no cities message]
    B -->|Yes| D[Print city list with indices]
    D --> E[Print road adjacency matrix]
    E --> F[Print budget adjacency matrix]
    F --> G([Return to menu])
    C --> G
```

---

## 7. Save to Files (Task 3)

```mermaid
flowchart TD
    A([saveToFiles called]) --> B[Open cities.txt]
    B --> C{File opened?}
    C -->|No| D[Show write error]
    C -->|Yes| E[Write header: Index City_Name]
    E --> F[Write each city row]
    F --> G[Close cities.txt]
    G --> H[Open roads.txt]
    H --> I{File opened?}
    I -->|No| J[Show write error]
    I -->|Yes| K[Write header: Nbr Road Budget]
    K --> L[Write each road record with budget]
    L --> M[Close roads.txt]
    D --> N([Done])
    J --> N
    M --> N
```
