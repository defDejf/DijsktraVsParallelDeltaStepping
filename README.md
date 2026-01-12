# Dijkstra's algorithm VS Parallel delta-stepping

Documentation describes project in commit 76e039067e0eef7cfc61feae52a6fb200e8feb7d.

[Link to gitlab repository.](https://gitlab.fel.cvut.cz/skopadav/b251pcc_shortest_path)

## Algorithm description

### Dijkstra's algorithm

Published in 1959 by Edsger W. Dijkstra, this algorithm solves the single-source shortest path problem.<br>
It`s original time complexity is  Θ(|V|^2) where V is the number of vertices.<br>
This however can be improved to Θ(|E|+|V|*log(|V|)) with usage if efficient priority queue.
<br>
In this project, algorithm was modified to return the path and path length from source to destination. <br>
It's original implementation finds the shortest paths to all achievable vertices from the source vertex.

#### Pseudocode

```
function Dijkstra(Graph, source, destination):

    if source = destination:
        return (0, [source])

    for each vertex v:
        dist[v] ← INF
        prev[v] ← undefined

    dist[source] ← 0
    priority queue Q
    Q.insert( (0, source) )

    while Q not empty:
        (dist, curr_vert) ← Q.extract_min()

        if curr_vert = destination:
            break

        if dist > dist[curr_vert]:
            continue

        for each edge (curr_vert → v) with weight w:
            alt ← dist[curr_vert] + w
            if alt < dist[v]:
                dist[v] ← alt
                prev[v] ← curr_vert
                Q.insert( (alt, v) )

    if dist[destination] = INF:
        return (INF, [])

    reconstruct path from prev[]
    
    return (dist[destination], path)
```
Based on pseudocode from: [Wikipedia](https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm)

### Parallel delta-stepping

The delta-stepping algorithm, introduced by Meyer and Sanders (2000), is a parallel-friendly variant of Dijkstra’s algorithm for the single-source shortest path problem.<br>
It works by dividing edges into light (weight ≤ delta) and heavy (weight > delta) categories and by grouping vertices into buckets by their current distances.<br>
<br>
Buckets are processed in increasing order - buckets with "lightest" vertices are processed first. <br>
<br>
For each bucket, all vertices inside it can be processed in parallel, because light-edge processing cannot decrease any vertex’s distance into a lower bucket.
Light edges are repeatedly processed until no improvements occur.<br>
Heavy edges are processed once, as any improvements are placed into future buckets.<br>
Heavy edges can be processed just once as the weight of the edge is guaranteed to place its destination vertex into a future bucket.

The choice of delta influences performance. In ideal scenario heuristics would be used to determine the optimal delta for each graph.<br>
However to keep reasonable complexity the user chooses delta in this project.<br>
<br>
In this project, delta-stepping was first implemented in single-threaded version to learn how the algorithm works <br>
and later as a multithreaded version where each bucket is processed by several threads using thread-local buckets for safe processing without locks.

---

## How to use

### Input file format

Program expects a text file in the following format:

```
    <number of nodes> <number of edges>
    0 <number of edges from vertex 0> <destination vertex 1> <weight of 1. edge> <destination vertex 2> <weight of 2. edge>
    1 <number of edges from vertex 1> <destination vertex 1> <weight of 1. edge> <destination vertex 2> <weight of 2. edge>
```

### Compilation

This guide was verified to work on Windows system.

1. Clone [git repository](https://gitlab.fel.cvut.cz/skopadav/b251pcc_shortest_path)
2. Navigate to project folder
3. Verify CmakeLists.txt, main.cpp files and src and include folders are present
4. Create your build directory (e.g. mkdir build)
5. Navigate to build directory
6. Generate build files
    - Using Visual Studio 2022: `cmake .. -G "Visual Studio 17 2022"`
7. Build project
    - Visual Studio: `cmake --build . --config Release`
8. Run executable. Located in `build/Release` under name `algoComparasion.exe`

### Command Line Interface

Default behaviour (no arguments): Run comparison of both algorithms on a randomly generated graph of default size. 

#### Available arguments

Input options
- --input \<file\>
  - Specify file from which to load graph. Expected format of graph specified higher in the document.
  - File must be in same directory as executable or specify path from the executable's location.
- --input stdin
  - Load graph from standard input.
- --graph \<string\>
  - Load graph from string provided as argument value.
- (no input option)
  - Generate a random graph with specified params. (See Graph generation)

Output options
- --output \<file\>
  - Specify file where to write results of the comparison. Using .txt is expected.
  - If no file is specified, results are written to std out.
- --save \<dir\>
  - Specify in which directory to save randomly generated graphs which were used for the comparison.
  - Graphs are saved with filenames graph_\<runIdx\>.
  - Non-existing directory will not be created.

Graph generation
- --nodes \<n\>
  - Number of vertices (default: 1000, max: 2 000 000).
- --edges \<m\>
  - Number of random edges (default: 5000, max: 10 000 000).
  - Each graph is generated with a spanning tree to ensure reachable destination and avoid short execution times<br>
  - which are not useful for comparison. Total number of edges is num_nodes + num_edges. 
- --weight \<w\>
  - Maximum edge weight (default: 100, max: 1 000 000).

Algorithm parameters
- --delta \<d\>
  - Delta value for delta-stepping (default: 10, max: 10 000)
- --threads \<t\>
  - Number of threads (default: auto, max: 64)
- --source \<v\>
  - Source vertex (default: 0)
- --destination \<v\>
  - Destination vertex (if not selected, last num_nodes-1 is used). 
  - Mandatory for non-random input.

Benchmarking
- --mode \<m\>
  - 0 (default) - both algorithms. 
  - 1 - Dijkstra only.
  - 2 - Parallel DeltaStepping only.
- --iterations \<k\>
  - Run comparison k times on random graphs (default: 1, max: 1000)
  - Allowed only for randomly generated graphs.

#### Example arguments

Examples are for Windows CMD environment. All are expected to be run while inside of directory with the executable. 

Default run
- `algoComparasion.exe`

Random graph with custom attributes
- `algoComparasion.exe --nodes 50000 --edges 200000 --weight 50`

Random graph with custom attributes multiple iterations and custom delta
- `algoComparasion.exe --nodes 50000 --edges 200000 --weight 50 --iterations 20 --delta 10`

Run only Dijkstra for multiple iterations
- `algoComparasion.exe --mode 1 --iterations 10`

Save generated graphs during benchmarking
- Directory must already exist
- `algoComparasion.exe --nodes 10000 --edges 50000 --iterations 3 --save graphs`

Save comparison results to file
- `algoComparasion.exe --iterations 2 --output results.txt`

### Output

Each run is finished by output. 
First the configuration used for the run is printed. That includes default values.<br>
Next the result of the run is printed. Each result is annotated by the algorithm name.<br><br>
Under each algorithm the times and path lengths are printed for each run along with the index of the run.<br>
On the last row average is displayed.
<br><br>
Lastly a check confirms whether all path length matched for their corresponding input.<br>
If they did not, program terminates with an error code.
<br><br>
Example output for options: `--delta 20 --weight 50 --nodes 2000000 --edges 10000 --iterations 5`

```
=== Algorithm Comparison Results ===
Configuration:
  Input mode: random
  Nodes:        2000000
  Edges:        10000
  Max weight:   50
  Iterations:   5
  Source:       0
  Destination:  1999999
  Delta:        20
  Threads:      16
  Mode:         0

Algorithm: DijkstraAlgorithm
  Run 0: 378 ms | Path len: 46
  Run 1: 519 ms | Path len: 53
  Run 2: 762 ms | Path len: 72
  Run 3: 21 ms | Path len: 20
  Run 4: 682 ms | Path len: 76
  Average: 472.4 ms

Algorithm: DeltaSteppingAlgorithm
  Run 0: 126 ms | Path len: 46
  Run 1: 111 ms | Path len: 53
  Run 2: 117 ms | Path len: 72
  Run 3: 135 ms | Path len: 20
  Run 4: 125 ms | Path len: 76
  Average: 122.8 ms

All path lengths match.

Done.
```

---

## Tests

Testing was done incrementally. Dijkstra's algorithm was the first to be implemented.<br>
It was verified by hand on the provided inputs as well as a few small and sparse random graphs.<br>
It was then used as a reference for the Delta-stepping algorithm, comparing path lengths for the same input.<br>
Once again the testing was done on the provided inputs as well as a range of randomly generated graphs.
<br><br>
Each provided input has it's output path visualized in Graphviz format in the folder testInputResults in the repository.<br>
There is not option to save graphs in the Graphviz format as it was used only for testing and debugging.<br>
If you wish to enable it, uncomment lines 62 and 76 in file AlgorithmComparator.cpp.

### Provided inputs

The testInputs was moved to the same directory as the executable before running.

- chain.txt
  - Simple chain graph.
  - Ran with: `--delta 3 --input testInputs/chain.txt --destination 3`
  - Expected path length: 3
- deadSource.txt
  - Source with no outgoing edges
  - Ran with `--delta 3 --input testInputs/deadSource.txt --destination 2`
  - Expected path length: INF
- differentPaths.txt
  - Two possible paths of equal lengths.
  - Ran with: `--delta 3 --input testInputs/differentPaths.txt --destination 4`
  - Expected path length: 5
  - Dijkstra and Delta-Stepping end up choosing different paths as shown in the Graphviz output.
- duplicateEdges.txt
  - Double edge between two nodes.
  - Ran with: `--delta 3 --input testInputs/duplicateEdges.txt --destination 1`
  - Expected path length: 2
- equalPaths.txt
  - Another test of paths with equal length.
  - Ran with: `--delta 3 --input testInputs/equalPaths.txt --destination 3`
  - Expected path length: 2
- selfLoop.txt
  - Graph containing a vertex with reflexive edge.
  - Ran with: `--delta 3 --input testInputs/selfLoop.txt --destination 1`
  - Expected path length: 1
- singleNode.txt
  - Single vertex graph where source = destination and contains reflexive edge.
  - Ran with: `--delta 3 --input testInputs/singleNode.txt --destination 0`
  - Expected path length: 0
- unreachableDestination.txt
  - Destination vertex has no incoming edges.
  - Ran with: `--delta 3 --input testInputs/unreachableDestination.txt --destination 1`
  - Expected path length: INF

---

## Result comparison

Following table contains average run times over 100 iterations for each random graph configuration.<br>
Program was ran through CLion IDE.<br>
Ran on release build with `--nodes N --edges M --threads 16 --weight 100 --delta 50 --iterations 100`

|  Nodes  |  Edges   | Dijkstra's runtime | Delta-stepping runtime |
|:-------:|:--------:|:------------------:|:----------------------:|
|  1000   |   5000   |        0ms         |         9.68ms         |
|  2500   |  12500   |        0ms         |         7.54ms         |
|  5000   |  25000   |        0ms         |         7.01ms         |
|  10000  |  50000   |       0.57ms       |         6.95ms         |
|  25000  |  125000  |       1.86ms       |         8.15ms         |
|  50000  |  250000  |       4.31ms       |        11.19ms         |
| 100000  |  500000  |       9.17ms       |        18.61ms         |
| 250000  | 1500000  |      27.86ms       |        48.48ms         |
| 500000  | 3000000  |      80.57ms       |        82.96ms         |
| 1000000 | 6000000  |      217.29ms      |        152.83ms        |
| 2000000 | 10000000 |      553.25ms      |        290.91ms        |

From the results we can conclude that for smaller graphs Dijkstra's algorithm is significantly 
faster as it does not perform any redundant work and has no thread-creating overhead.<br>
However for large graphs the Delta-stepping algorithm takes lead as parallelism inside buckets can be used to its full advantage.<br>
Also it would be possible to significantly improve the performance of the algorithm by choosing a better fitting delta. (Outlined in resource no. 5).

## Project structure and class Description

Short description and explanations of the project classes. Not every method is described and often they are not complex or interesting.

### CliController

Responsible for parsing command lien arguments and preparing unified Options struct for the execution.<br>
handles validation of user input as well, providing an error message if illegal or unknown arguments.

#### struct Options

Represents the configuration for the execution of the program. Holds default values.

#### static Options parse(int argc, char* argv[])

Parses the command line options and validates them. Returns a filled Options struct.
Terminates program with error code and message is illegal input is encountered.

#### static void printHelp()

Prints help text with available commands and constraints. Originally wanted to implement it with --option as param but<br>
decided to always print all as there are not that many available arguments.

### Graph

Represents an undirected weighted graph with non-negative edge weights.
Vertex itself does not have its own class, instead is represented by an index position inside a vector.<br>
On that position a vector of edges is present - adjacent list.
<br><br>
Methods that save graph to Graphviz format are not described as they were used just for testing and debugging purposes.

#### struct Edge

Represents and edge, specified by destination vertex and the edge weight.<br>
Destination vertex is represented by size_t (vertex index in the vector of adjacent lists)

#### void addEdge(size_t from, size_t to, uint32_t weight)

Inserts new Edge struct to the vector at vertices\[from\].<br>
Runs no checks on bounds of from and to to not hinder performance.

#### const std::vector<Edge>& neighbours(size_t vertexId) const

Returns the vector of neighbours of the specified vertex.
Runs no checks on bounds of vertexId to not hinder performance.

#### void saveToStream(std::ostream& out) const

Write graph to stream in the same format as is used for input.

### GraphGenerator

Responsible for generating random graphs with given constraints.

#### static Graph generateRandom(std::size_t nodeCount, std::size_t edgeCount, uint32_t maxWeight)

Generates a random undirected graph with nodeCound vertices and edgeCount random edges with weight up to maxWeight.<br>
After random edges are generated a random spanning tree is added to ensure all nodes are reachable and the performance <br>
of the algorithms can be meaningfully measures. With fully random graphs the execution times were very short as there was a large chance<br>
of the source being in a small, isolated component.<br><br>
Total number of edges ends up being edgeCount + nodeCount.

### GraphParser

Loads graph object from various inputs.

#### static Graph parseFromStream(std::istream& input)

Attempts to parse graph from specified input stream. Runs simple checks when parsing input to ensure graph is correct.<br>
If illegal value is encountered the program terminates with exit failure and specifies on which line the error happened. 

### AlgorithmComparator

Runs two ShortestPathAlgorithm objects and returns their results.

#### struct Result

Represents result of a full comparison. <br>
Contains name of algorithm, runtimes for each iteration, average runtime and paths with their lengths for each iteration.

#### std::pair<std::chrono::milliseconds,std::pair<uint64_t, std::vector<size_t>>> runOnce(const Graph& graph, ShortestPathAlgorithm& algorithm, size_t source, size_t destination)

Performs a single run on specified algorithm and returns the runtime along path length and path vertices.<br>
Execution time is measures only inside this method to ensure no graph-generation time or output saving time is measured.

#### std::vector<Result> run(const CLIController::Options& options)

Controller method that handles running both algorithms on the same input.<br>
Loads or generates graph, runs both algorithms and saves results.<br>
Can save used graphs to specified directory.

### ShortestPathAlgorithm

Base class representing a shortest path algorithm. Decided to use a common parent class in case more algorithms would be implemented.

#### virtual std::string name() const = 0

Method to get the name of the algorithm.

#### virtual std::pair<uint64_t, std::vector<size_t>> compute(const Graph& graph, size_t source, size_t destination) = 0

Method that returns the path length and path from source to destination on input graph.<br>
If destination is not reachable path is expected to be returned empty with length equal to std::numeric_limits<uint64_t>::max().

### DijkstraAlgorithm

Implements Dijkstra’s algorithm using a binary min-heap (priority queue).<br>
Efficient for sparse graphs and provides correct shortest paths for all non-negative weights.

### DeltaSteppingAlgorithm

Implements parallel delta-stepping algorithm.<br>
Uses buckets to group vertices of similar weight and then processes them in parallel within the same bucket.

#### void initialize(size_t n, size_t source,std::vector<std::atomic<uint64_t>>& dist,std::vector<size_t>& prev,std::vector<Bucket>& buckets)

Prepares and resizes distance and prev vectors, puts source in first bucket before execution.

#### void processBucket( size_t bucketIndex, const Graph& graph, std::vector<std::atomic<uint64_t>>& dist, std::vector<size_t>& prev, std::vector<Bucket>& buckets)

Processes single bucket at bucketIndex. Processing is done until the current bucket is empty.<br>
This can allow for some redundant work, however that is offset by the parallel processing.<br>
Splits the current nodes into chunks which are the assigned to threads. Waits until all threads finish processing.<br>
Each thread gets its own vector to ensure no race conditions and avoid wait time for mutexes.<br>
After all threads finish their results are sorted into appropriate buckets.<br>
In the end heavy edges are processed with very similar principle, but they are processed just once <br>
as their weight guarantees the destination vertex will not end up in the same bucket.  

#### void lightEdgeThread( const Graph& graph, const std::vector<size_t>& S, size_t begin, size_t end, std::vector<std::atomic<uint64_t>>& dist, std::vector<size_t>& prev, std::vector<size_t>& localInserts) const

Processes the assigned chunk of edges. If a heavy edge is encountered the iteration is skipped.<br>
For all light edges the distance to their destination vertex is updated if it is an improvement.<br>
The best distances are all atomic so there is no need for extra access control.<br>
But this design requires the use of compare_exchange_weak inside a while loop to ensure the value is current and correct.

#### void heavyEdgeThread(const Graph &graph,const std::vector<size_t> &finalVertexBucket,size_t begin,size_t end,std::vector<std::atomic<uint64_t>> &distances,std::vector<size_t> &prev,std::vector<std::vector<size_t>> &localBuckets, size_t threadId) const

Processes the assigned chunk of edges. If a light edge is encountered the iteration is skipped.<br>
For all heavy edges the distance to their destination vertex is updated if it is an improvement.<br>
Updated vertices are inserted into thread-local vectors to avoid race conditions.<br>
Thread-local buckets are then merged safely after all threads finish execution.

### DeltaSteppingSingleThreadAlgorithm

This class was an in-between step during Delta-stepping algorithm implementation.<br>
Used to understand how the algorithm works before implementing multi-threading.<br>
It is not available to use in the comparison as it is very slow - it has all the disadvantages of redundant work<br>
with none of the advantaged of parallel processing.<br>
I decided to leave it in the project as an example.

---

## Sources and use of AI

### Used resources

1. [Parallel single-source shortest path algorithm - Wikipedia](https://en.wikipedia.org/wiki/Parallel_single-source_shortest_path_algorithm)
2. [Dijkstra's algorithm - Wikipedia](https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm)
3. [Dijkstra's Algorithm - Geeks for Geeks](https://www.geeksforgeeks.org/dsa/dijkstras-shortest-path-algorithm-greedy-algo-7/)
4. [Delta-stepping - YouTube](https://www.youtube.com/watch?v=aa2EhuPrjQg)
5. [Efficient Stepping Algorithms and Implementations for Parallel Shortest Paths - YouTube](https://www.youtube.com/watch?v=QZdrG3ZsDVo)
6. [delta-stepping - Github](https://github.com/tanshoo/delta-stepping/tree/main)
   - This is hybridization with Bellman-Ford and on a way more advanced level than I am able to code.<br>Went through readme and core to try and understand the overall structure and design.
7. [Δ-stepping: a parallelizable shortest path algorithm - PDF presentation](https://jshun.csail.mit.edu/6506-f25/lectures/lecture12-1.pdf)
8. [∆-stepping: a parallelizable shortest path algorithm - Full article](https://pdf.sciencedirectassets.com/272497/1-s2.0-S0196677400X0079X/1-s2.0-S0196677403000762/main.pdf?X-Amz-Security-Token=IQoJb3JpZ2luX2VjEMv%2F%2F%2F%2F%2F%2F%2F%2F%2F%2FwEaCXVzLWVhc3QtMSJGMEQCIE%2BAYG31ZGm%2Fuqqlg4jjythcaastpEic9u%2BeBiuGahFJAiARBL%2F%2B3pwmbe5Q4jDJ8OwDcYnzyi4LqxOKslpK3dqeDiq8BQiT%2F%2F%2F%2F%2F%2F%2F%2F%2F%2F8BEAUaDDA1OTAwMzU0Njg2NSIMpQhgval4lk9ioyQ3KpAFpb7IoCz7dIueN6lgdWRvx2d6MRU5sXQQ2EcPx8fr3QUo6IulYvqgvz6fiJSTaAvAbCPBLf%2FAm9UuzFsrHzLeiKP27qMp3Wwwx4JS4LGwzS7Mc9IbyiCiaaaHB8sTKF%2BD1PszqfMpSC%2FxvD%2FzUibqRngJ%2BijVP2KU28KRtJfS3T2svjxnI%2FpuwEf0Nx4HEtJzVwgobibmy%2Fp5IfQrnkA8wKStwFVZfxVwt57nGkDkpq8ny%2FXDqkX8%2FYmFpX4%2FALv1TGSki8zlbuPA5W3aVPztme5hV57S0lDLhTqCbYJshNaTmXt5MeKgyKbRvKDR9G6MoPKvhMI1ZUZXAd3qEWO0oT5u78H1B%2FmkB9WhGdHBBQG%2FsSVgX9SEXlcHxJct11sTI7p3I6EZDuHE4fgSpTMBYll1xIBYidb3DpGa%2FJMjRAJABBvF1vWoQrjDr7cuSxpmEFJDeFQ7ifjUcKB4hOtJzCkrjhmV9I3RwZsa5vF3bVR77R%2FUX4zHENNfLAwBSmME%2B7xQp%2BrG%2FXqOHAtrBWO99bIWGYDsqHl%2Fv8tMBJw37T%2B%2BT%2B3lldiRn%2FbNRLhnviZJwSv%2FYuvZY0WkD7L70ed7z9gm3UaJjhx988Bj%2F1q%2BBzToAgAyUeyOhUGE7MhnbMDUcPk5ZcExcoG4i69YL30%2BZdRSSfeZICyXi5Zu3rIiYxs41hY%2Fls0GKJTyh9erCAd5E0n4X9RAB%2F0bPEThMdsjRQmsz0CiUx%2BNGHnTkQe8pIsPlxtCZ1z7OIn1zS2YyTE5D4yvbOGnQ%2B7ugYFOsPXsK7mnw57ChcHCNaAOfv1ORCKT97h%2FWA9K3Z%2Fo%2B8OI4f5WGqThfTRKNMrDWenC%2FLDICYLVlSbrEOFsvO1tmBYT8tow5Oj%2FygY6sgGB3cbPy%2FHTdN%2FhZn2iDOYk%2FPngB18elOIFzc9NWU1psw2UV96e%2BZrYUQ%2BqYI8SVDWL2Wco4%2FBg6dprxQw5fl9G4MLrEcfKWM9zE0JB5ExtXYGX%2FTsQCRMVDRTpUryW5aiiM5vsZ5pCpgjDSejqtchTvIxS0Yb68uR%2FKPjxMKStzlBs9Cu9KCAd07LmPryLIcoFPrD8QPEc2SqqyxLa4006JDEGSQ1IN0ndafmTRZ0I2oLW&X-Amz-Algorithm=AWS4-HMAC-SHA256&X-Amz-Date=20260108T192110Z&X-Amz-SignedHeaders=host&X-Amz-Expires=300&X-Amz-Credential=ASIAQ3PHCVTYTLSTVWGD%2F20260108%2Fus-east-1%2Fs3%2Faws4_request&X-Amz-Signature=e856c311798bf8ee8982cbf112b55419fdb862991f0fa070971351d78f8519ee&hash=ce9b9fdf5a99b1b41515fc055f9c5d78687357c601dd5853796b25ab93077b7d&host=68042c943591013ac2b2430a89b270f6af2c76d8dfd086a07176afe7c76c2c61&pii=S0196677403000762&tid=spdf-48949cf5-67ea-4a4e-aac4-2911c6274607&sid=8fd9db513a795242221abe575d80161653e6gxrqb&type=client&tsoh=d3d3LnNjaWVuY2VkaXJlY3QuY29t&rh=d3d3LnNjaWVuY2VkaXJlY3QuY29t&ua=191a5a01020355005655&rr=9bae0e71e8fff99a&cc=cz)

### Use of AI

- Help text was mostly Chat-GPT generated based on CliController implementation of validate() method and default values specified in CliController header.
- In main.cpp the output printing was mostly Chat-GPT generated based on Results and Options structs<br>
and requirements to show both the running config and the iterations while comparing path lengths for both algorithms (if applicable).
- Best way of efficient graph representation was discussed - Chat-GPT ended up recommending to not have a Vertex class<br>
and instead store just adjacency lists and have the vertex be represented by the index of the adjacency list.
- A guide was requested from Chat-GPT to explain and show how to work with atomic values between threads.



