# Campus Route Finder

A Data Structures project: pick two campus places and get the shortest route or the one with the fewest stops.
C++ does the data structure work, Node/Express runs it, and a web page shows the result.

## Demo video
https://drive.google.com/file/d/1FvDBMa4govwGFfVT9m8pO6_zD581OT-B/view?usp=sharing

## What you need
- Node.js (includes npm)
- g++ (on Windows, install MinGW-w64 and add its `bin` folder to PATH)
- An internet connection (`npm install` downloads Express)

Check they are installed:

    node -v
    g++ --version

## How to start
1. Unzip the project and open a terminal in the `campus-route-finder` folder.
2. Install the server packages (first time only): `npm install`
3. Compile the C++ code: `npm run build`
4. Start the server: `npm start`
5. Open http://localhost:3000 in your browser.

Press Ctrl+C in the terminal to stop the server.

## How to use
1. Choose a **Start** place.
2. Choose a **Destination**.
3. Choose **Shortest distance** (Dijkstra) or **Fewest stops** (BFS).
4. Click **Find route**. The route lights up on the map. The places appear in walking order with the total distance or number of stops.

For "Fewest stops", the number counts roads walked, including the last one into the destination.

## Changing the map
Edit `roads.txt`. Each line is one two-way road: `PlaceA PlaceB metres`

    Library CS_Block 100

- Use `_` instead of spaces in names. Names are case-sensitive.
- Use positive whole numbers for distances.
- The limit is 20 places (change MAX in engine.cpp and recompile for more).
- Refresh the page after saving. No recompile is needed.

The included distances are made-up sample data.

## Files
| File | Purpose |
|---|---|
| `engine.cpp` | Graph, linked lists, hash table, queue, stack and the algorithms |
| `server.js` | Runs the C++ program and serves the website |
| `public/index.html` | The web page and campus map |
| `roads.txt` | Map data |

## Common problems
- **"C++ engine failed"**: run `npm run build`, then try again.
- **`g++` is not recognized**: MinGW is missing or not on PATH.
- **Port 3000 already in use**: close the other program, or change `3000` in `server.js`.
- **Code changes not showing**: rebuild after editing `engine.cpp`; restart after editing `server.js`.
