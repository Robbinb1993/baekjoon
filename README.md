# Baekjoon solutions

My C++ solutions for [Baekjoon Online Judge](https://www.acmicpc.net/).

| Problem | Solution | Approach | Time complexity |
| --- | --- | --- | --- |
| [1006](https://acmicpc.net/problem/1006) | [Choragi the Invader](1006_choragi_the_invader.cc) | **Bitmask DP** on a 2×N grid with a first-column mask for wraparound | `O(n)` |
| [1014](https://acmicpc.net/problem/1014) | [No Cheating](1014_no_cheating.cc) | **Hopcroft–Karp** on seat conflicts between even and odd columns<details><summary>Why subtracting the matching gives the seat count</summary><p>A conflict always spans adjacent columns, so the graph is bipartite by column parity. A valid seating is an independent set. Its complement covers every conflict, and Kőnig's theorem equates the minimum cover size with the maximum matching size. Subtract the matching size from the number of usable seats.</p></details> | `O(rc√(rc))` |
| [1253](https://acmicpc.net/problem/1253) | [Good](1253_good.cc) | **Sort + two pointers** to test whether each value is the sum of two other entries | `O(n²)` |
| [1280](https://acmicpc.net/problem/1280) | [Planting Trees](1280_planting_trees.cc) | **Segment tree** for counts and coordinate sums of earlier trees<details><summary>How the aggregate gives the planting cost</summary><p>For a new tree at `x`, let `cL` and `sL` be the count and coordinate sum at or to the left of `x`. Their total distance is `x·cL − sL`. The right side contributes `sR − x·cR`, using the full totals minus the left aggregate. Multiply the costs modulo 1,000,000,007 starting with the second tree.</p></details> | `O(U + n log U)` for `U` coordinate slots |
| [1420](https://acmicpc.net/problem/1420) | [Don't Go to School](1420_dont_go_to_school.cc) | **Max flow** with vertex splitting and Ford–Fulkerson for a minimum vertex cut<details><summary>Why max flow counts the tiles to block</summary><p>Split each blockable tile into an entrance and an exit joined by an edge of capacity 1. For nonadjacent endpoints, max flow counts paths that share no intermediate tiles, and max-flow min-cut gives the same number of tiles needed to block every route.</p></details> | `O(rc)` |
| [1602](https://acmicpc.net/problem/1602) | [Fugitive Monkey](1602_fugitive_monkey.cc) | **Floyd–Warshall** in increasing holdup order<details><summary>Why processing holdup times in order works</summary><p>For active endpoints, consider only paths through vertices activated so far. `dist` is the shortest distance among those paths. `distWithHoldup` is the lowest total cost so far: path length plus the largest holdup on that same path.</p><p>Activate vertices in order of increasing holdup time. For each new vertex `k`, update `dist[u][v] = min(dist[u][v], dist[u][k] + dist[k][v])`. Then, for active endpoints, try the updated `dist[u][v] + holdup[k]` against the best total cost so far.</p><p>If the shortest path avoids `k` entirely, it was already available at an earlier step that added no more than `holdup[k]` to its length. A path first becomes eligible when all its vertices are active, including both endpoints. At that step, the newly activated vertex has the largest holdup on the path. Once all vertices are active, the best total cost so far is the global optimum.</p></details> | `O(n³ + m + q)` |
| [1605](https://acmicpc.net/problem/1605) | [Longest Repeated Substring](1605_longest_repeated_substring.cc) | **Suffix tree** to find the deepest internal node | `O(n)` |
| [1648](https://acmicpc.net/problem/1648) | [Grid Fill](1648_grid_fill.cc) | **Bitmask DP** for domino tilings | `O(rc·2ᶜ)` |
| [1693](https://acmicpc.net/problem/1693) | [Tree Coloring](1693_tree_coloring.cc) | **Tree DP** with a logarithmic color bound<details><summary>Why extra colors help and how many to try</summary><p>Think bottom-up: three subtrees may be cheapest with root colors 1, 2, and 3. Giving their parent color 4 can cost less than forcing one of those subtrees to change its root color.</p><p>The tricky part is bounding the colors that the tree DP needs to try. In a minimum-cost coloring, a node of color `k` must have a neighbor of every lower color. If one is missing, recoloring the node with that color lowers the cost.</p><p>Root the tree at the node of color `k` and follow only lower colors. Every lower color must appear among the children, since the parent has a higher color. Counting down, each new color adds one distinct child per node already counted: one of color `k−1`, two of color `k−2`, four of color `k−3`, and so on. The count doubles for each of the `k−1` lower colors, so a node of color `k` requires at least `2^(k−1)` nodes in the tree, counting itself.</p><p>Thus `k ≤ floor(log₂ n) + 1`. For `n ≤ 100,000`, 17 colors suffice, so the solution's limit of 20 is safe.</p></details> | `O(nk²)` |
| [2042](https://acmicpc.net/problem/2042) | [Interval Sums](2042_interval_sums.cc) | **Segment tree** for point assignments and range sums | `O(n + q log n)` |
| [2243](https://acmicpc.net/problem/2243) | [Candy Box](2243_candy_box.cc) | **Segment tree** of flavor counts to find and remove the k-th candy | `O(U + q log U)` for `U` flavors |
| [2336](https://acmicpc.net/problem/2336) | [Excellent Students](2336_excellent_students.cc) | **Segment tree** for prefix minima while processing students by X rank<details><summary>Why the prefix minimum is enough</summary><p>Process students in increasing `X` rank. Every student already in the tree ranks better in `X`. For a student with ranks `(x, y, z)`, query the smallest `Z` among stored students with `Y` in `[1, y−1]`. If that minimum is below `z`, someone ranks better in all three exams. Otherwise the student is excellent: everyone still to come ranks worse in `X`. Then store `z` at index `y`.</p></details> | `O(n log n)` |
| [2873](https://acmicpc.net/problem/2873) | [Roller Coaster](2873_rollercoaster.cc) | **Constructive** zigzag path based on grid parity | `O(rc)` |
| [2887](https://acmicpc.net/problem/2887) | [Svemir](2887_svemir.cc) | **Minimum spanning tree** with Prim on edges between coordinate neighbors | `O(n log n)` |
| [3015](https://acmicpc.net/problem/3015) | [Oasis Reunion](3015_oasis_reunion.cc) | **Monotonic stack** with counts for equal heights | `O(n)` |
| [3197](https://acmicpc.net/problem/3197) | [Swan Lake](3197_swan_lake.cc) | **Multi-source BFS + Union-Find** for incremental connectivity | `O(rc·α(rc))` |
| [5719](https://acmicpc.net/problem/5719) | [Almost Shortest Path](5719_almost_shortest_path.cc) | **Dijkstra** twice, blocking all shortest-path edges between runs | `O(n² + m log n)` |
| [8462](https://acmicpc.net/problem/8462) | [Power of an Array](8462_to_power_of_an_array.cc) | **Mo's algorithm** with frequency updates | `O(q log q + (n + q)√n)` |
| [8986](https://acmicpc.net/problem/8986) | [Telegraph Poles](8986_telegraph_poles.cc) | **Binary search** on adjacent costs to minimize total pole movement over spacings up to `X` | `O(n log X)` |
| [9249](https://acmicpc.net/problem/9249) | [Longest Common Substring](9249_longest_common_substring.cc) | **Suffix tree** to find the deepest node with suffixes from both strings | `O(n)` |
| [9373](https://acmicpc.net/problem/9373) | [Getting Through](9373_getting_through.cc) | **Binary search + DFS** to check whether obstacles connect both walls | `O((n + 1)² log(w/ε))` |
| [10167](https://acmicpc.net/problem/10167) | [Gold Mines](10167_gold_mines.cc) | **Segment tree** for the best x-interval while adding mines in increasing y order from each fixed lower y-bound | `O(n² log n)` |
| [10265](https://acmicpc.net/problem/10265) | [MT](10265_MT.cc) | **Functional graph + knapsack DP** with a range of choices per component<details><summary>Why each component offers a range of group sizes</summary><p>Each component has one directed cycle. Inviting anyone in the component forces the whole cycle to attend. Once the cycle is selected, add people one at a time in outward order from the cycle so each person's dependency is already selected. Thus a component contributes either zero people or any count from its cycle length to its full size.</p></details> | `O(nk)` for a bus with `k` seats |
| [10266](https://acmicpc.net/problem/10266) | [Clock Pictures](10266_clock_pictures.cc) | **Sort + KMP** to match circular angle gaps in a doubled gap sequence | `O(n log n)` |
| [10986](https://acmicpc.net/problem/10986) | [Remainder Sum](10986_remainder_sum.cc) | **Prefix remainders** to count subarrays with a sum divisible by M | `O(n)` |
| [11479](https://acmicpc.net/problem/11479) | [Distinct Substrings 2](11479_number_of_distinct_substrings_2.cc) | **Suffix tree** to count distinct substrings from edge lengths | `O(n)` |
| [13141](https://acmicpc.net/problem/13141) | [Ignition](13141_ignition.cc) | **Dijkstra** from each start vertex, then find when fire from both ends finishes each edge | `O(n(n + m) log(n + m))` |
| [13164](https://acmicpc.net/problem/13164) | [Happy Kindergarten](13164_happy_kindergarten.cc) | **Greedy** split at the largest adjacent height gaps | `O(n log n)` |
| [13263](https://acmicpc.net/problem/13263) | [Sawing Trees](13263_sawing_trees.cc) | **DP + monotone convex hull trick** for minimum cutting cost | `O(n)` |
| [13308](https://acmicpc.net/problem/13308) | [Gas Stations](13308_gas_stations.cc) | **Dijkstra** over (city, cheapest fuel price so far), with price limit P | `O(nP + mP log(mP))` |
| [13334](https://acmicpc.net/problem/13334) | [Railway](13334_railway.cc) | **Sweep line** over sorted starts and ends to count intervals fully covered by a length-`d` segment | `O(n log n)` |
| [13504](https://acmicpc.net/problem/13504) | [XOR Sum](13504_xor_sum.cc) | **Prefix XOR + greedy bit selection** with hash sets of masked prefixes<details><summary>Why the hash lookup can choose each bit</summary><p>A subarray XOR is the XOR of two prefix XORs. Test bits from most to least significant, keeping the already chosen higher bits. For a tentative value `candidate`, a masked prefix `v` can produce it exactly when the same set contains `candidate ^ v`.</p></details> | Expected `O(nB)` per test case for `B = 31` bits |
| [13511](https://acmicpc.net/problem/13511) | [Tree and Queries 2](13511_tree_and_queries_2.cc) | **Binary lifting** for path distances and k-th vertices | `O((n + q) log n)` |
| [13925](https://acmicpc.net/problem/13925) | [Sequence and Queries 13](13925_sequence_and_queries_13.cc) | **Lazy segment tree** with affine updates for range add, multiply, and assign | `O(n + q log n)` |
| [14287](https://acmicpc.net/problem/14287) | [Company Culture 3](14287_company_culture_3.cc) | **Euler tour + Fenwick tree** for point updates and subtree sums of praise | `O(n + q log n)` |
| [14572](https://acmicpc.net/problem/14572) | [Study Group](14572_study_group.cc) | **Sliding window** over sorted skill levels, counting algorithms known by some but not all members | `O(n log n + nk)` |
| [14725](https://acmicpc.net/problem/14725) | [Ant Nest](14725_ant_nest.cc) | **Trie** of food names with ordered children for lexicographic output | `O(s log(b + 1) + p)` for input length `s`, max branching `b`, and output length `p` |
| [14939](https://acmicpc.net/problem/14939) | [Lights Out](14939_lights_out.cc) | **Bitmask enumeration** of first-row presses, then press below each remaining light | `O(rc·2ᶜ)` |
| [15678](https://acmicpc.net/problem/15678) | [Yonsei Aqua Park](15678_yonsei_aqua_park.cc) | **DP + monotonic deque** for the best next jump | `O(n)` |
| [15824](https://acmicpc.net/problem/15824) | [Capsaicin](15824_capsaicin.cc) | **Sort + combinatorics** to count each value's contribution as a subset minimum and maximum | `O(n log n)` |
| [16908](https://acmicpc.net/problem/16908) | [Longest Common Substring of K Strings](16908_longest_common_substring.cc) | **Suffix tree** with bitmasks to find the deepest node shared by all k strings | `O(n log k)` |
| [16993](https://acmicpc.net/problem/16993) | [Maximum Subarray Sum Queries](16993_maximum_subarray_sum_queries.cc) | **Segment tree** storing sum, best prefix, suffix, and subarray | `O(n + q log n)` |
| [17071](https://acmicpc.net/problem/17071) | [Hide and Seek 5](17071_hide_and_seek_5.cc) | **Bitset simulation** of reachable positions up to L | `O(L√L)` |
| [24505](https://acmicpc.net/problem/24505) | [blobhyperthink](24505_blobhyperthink.cc) | **DP + segment trees** to count length-11 increasing subsequences by value and index | `O(kn log n)` for length `k = 11` |

<details>
<summary>Browse solutions by topic</summary>

These tags reflect the techniques used here. A solution can appear under more than one topic.

- **BFS:** [3197](3197_swan_lake.cc)
- **Binary lifting:** [13511](13511_tree_and_queries_2.cc)
- **Binary search:** [8986](8986_telegraph_poles.cc), [9373](9373_getting_through.cc)
- **Bipartite matching:** [1014](1014_no_cheating.cc)
- **Bitmask DP:** [1006](1006_choragi_the_invader.cc), [1648](1648_grid_fill.cc)
- **Bitmask enumeration:** [14939](14939_lights_out.cc)
- **Bitset:** [17071](17071_hide_and_seek_5.cc)
- **Combinatorics:** [15824](15824_capsaicin.cc)
- **Constructive algorithms:** [2873](2873_rollercoaster.cc)
- **Convex hull trick:** [13263](13263_sawing_trees.cc)
- **Coordinate compression:** [10167](10167_gold_mines.cc)
- **DFS:** [5719](5719_almost_shortest_path.cc), [9373](9373_getting_through.cc), [14287](14287_company_culture_3.cc)
- **Dijkstra:** [5719](5719_almost_shortest_path.cc), [13308](13308_gas_stations.cc), [13141](13141_ignition.cc)
- **Disjoint set union (DSU):** [3197](3197_swan_lake.cc)
- **Dominance queries:** [2336](2336_excellent_students.cc)
- **Dynamic programming:** [1006](1006_choragi_the_invader.cc), [1648](1648_grid_fill.cc), [1693](1693_tree_coloring.cc), [10265](10265_MT.cc), [13263](13263_sawing_trees.cc), [15678](15678_yonsei_aqua_park.cc), [24505](24505_blobhyperthink.cc)
- **Euler tour:** [14287](14287_company_culture_3.cc)
- **Fenwick tree:** [14287](14287_company_culture_3.cc)
- **Floyd–Warshall:** [1602](1602_fugitive_monkey.cc)
- **Functional graphs:** [10265](10265_MT.cc)
- **Geometry:** [2887](2887_svemir.cc), [9373](9373_getting_through.cc)
- **Greedy:** [13164](13164_happy_kindergarten.cc)
- **KMP:** [10266](10266_clock_pictures.cc)
- **Knapsack DP:** [10265](10265_MT.cc)
- **Lazy propagation:** [13925](13925_sequence_and_queries_13.cc)
- **Longest common substring:** [9249](9249_longest_common_substring.cc), [16908](16908_longest_common_substring.cc)
- **Lowest common ancestor (LCA):** [13511](13511_tree_and_queries_2.cc)
- **Max flow / min cut:** [1420](1420_dont_go_to_school.cc)
- **Maximum subarray:** [10167](10167_gold_mines.cc), [16993](16993_maximum_subarray_sum_queries.cc)
- **Minimum spanning tree:** [2887](2887_svemir.cc)
- **Mo's algorithm:** [8462](8462_to_power_of_an_array.cc)
- **Monotonic deque:** [15678](15678_yonsei_aqua_park.cc)
- **Monotonic stack:** [3015](3015_oasis_reunion.cc)
- **Order statistics:** [2243](2243_candy_box.cc)
- **Prefix sums:** [10986](10986_remainder_sum.cc)
- **Prefix XOR:** [13504](13504_xor_sum.cc)
- **Segment tree:** [1280](1280_planting_trees.cc), [2336](2336_excellent_students.cc), [10167](10167_gold_mines.cc), [16993](16993_maximum_subarray_sum_queries.cc), [2243](2243_candy_box.cc), [13925](13925_sequence_and_queries_13.cc), [24505](24505_blobhyperthink.cc), [2042](2042_interval_sums.cc)
- **Simulation:** [17071](17071_hide_and_seek_5.cc)
- **Sliding window:** [14572](14572_study_group.cc)
- **Suffix tree:** [1605](1605_longest_repeated_substring.cc), [9249](9249_longest_common_substring.cc), [11479](11479_number_of_distinct_substrings_2.cc), [16908](16908_longest_common_substring.cc)
- **Sweep line:** [13334](13334_railway.cc)
- **Tree DP:** [1693](1693_tree_coloring.cc)
- **Trie:** [14725](14725_ant_nest.cc)
- **Two pointers:** [1253](1253_good.cc)

</details>

Compile and run one solution at a time. For example:

```sh
mkdir -p build
g++ -std=c++20 -O2 2887_svemir.cc -o build/2887
./build/2887 < input.txt
```
