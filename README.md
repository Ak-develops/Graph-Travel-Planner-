# 🚗 Travel Planner using Graph Algorithms

This project is a C++ console-based travel route planner that helps users find optimal routes between real Indian cities based on **distance**, **travel time**, and **cost**. Built using core graph data structures and algorithms like Dijkstra’s, it supports multiple travel modes and multi-city route planning.

---

## 📌 Key Features

- ✅ Real Indian cities and routes (from `routes.txt`)
- 🧭 Find shortest paths based on:
  - Minimum distance
  - Minimum time
  - Minimum cost
  - Multi-criteria (user-defined priority)
- 🗺️ Add up to **2 intermediate cities** to visit between source and destination
- 🔄 Case-insensitive city name input
- 📋 Displays **distance**, **time**, and **cost** for each route
- 💡 Suggests cities when input is partial or ambiguous
- 🔢 Shows **top 3** best paths for multi-city trips
- 🧠 Combined score calculated using user-specified preferences (fastest, cheapest, etc.)

---

## 📂 Project Structure

Travel-Planner/
│
├── main.cpp # Main C++ source code
├── routes.txt # List of city-to-city routes (real data)
└── README.md # This documentation file


---

## 📎 Input Format – `routes.txt`

Each line in `routes.txt` contains:

SourceCity DestinationCity Distance(KM) Time(Hours) Cost(INR)


✅ **Example**:

Delhi Mumbai 1400 18 2200
Delhi Jaipur 270 4.5 500
Mumbai Pune 150 3 400
Bangalore Hyderabad 570 8 850
Kolkata Patna 600 9 700


---

## 🏗️ How It Works

### 🔧 Algorithm
- Graph is implemented using an **adjacency list**
- Each edge has 3 weights: **distance, time, and cost**
- Uses **Dijkstra’s Algorithm** with a custom weighting function based on mode:
  - Fast: minimize time
  - Cost-effective: minimize cost
  - Shortest: minimize distance
  - Balanced: minimize a combination of all three

### 🧮 Combined Score (in Balanced mode)
If mode is “Balanced”, each edge weight is calculated as:

CombinedWeight = w1 * distance + w2 * time + w3 * cost

Where `w1`, `w2`, `w3` are weights chosen by user summing to 1.

---

Enter source city: DELHI
Found: delhi

Enter destination city: JAIPUR
Found: jaipur

Do you want to add intermediate cities (max 2)? y
Enter intermediate city 1: agra
Found: agra
Enter intermediate city 2: kota
Found: kota

Choose your travel preference:
1. Fastest
2. Cost-effective
3. Shortest
4. Balanced (multi-criteria)

Enter choice: 4
Enter weight for distance (0-1): 0.4
Enter weight for time (0-1): 0.3
Enter weight for cost (0-1): 0.3

=> Balanced PATH
delhi → agra → kota → jaipur
Total Distance: 740.00 km
Total Time: 12.00 hours
Total Cost: ₹ 1100
Combined Score: 680.20

📘 Concepts Practiced
Graph Data Structures (Adjacency List)

File I/O

Priority Queue (Min Heap) in Dijkstra's Algorithm

String processing (case-insensitive input)

Multi-path routing with constraints

Real-world data handling

👨‍💻 Author
Ankit Kumar
B.Tech, AI & Data Engineering,
MNIT Jaipur,
India

