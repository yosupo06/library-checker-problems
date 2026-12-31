## @{keyword.statement}

@{lang.en}

You are given a directed graph on vertices $0, 1, \ldots, N-1$.
Decompose it into strongly connected components and print them in topological order.

The string $S_i$ encodes the outgoing edges of vertex $i$ in hexadecimal.
Number the digits from $0$ starting at the left.
There is an edge from $i$ to $j$ if and only if bit $j \bmod 4$ of digit $\lfloor j/4 \rfloor$ of $S_i$ is set.
Bit $0$ is the least significant bit. Self-loops are allowed.

For example, if $N=5$ and $S_0=\mathtt{A1}$, the edges from vertex $0$ go to vertices $1,3,4$.

@{lang.ja}

頂点 $0, 1, \ldots, N-1$ からなる有向グラフが与えられます。
このグラフを強連結成分分解し、各成分をトポロジカル順に出力してください。

文字列 $S_i$ は頂点 $i$ から出る辺を $16$ 進表記で表します。
左端を $0$ 桁目とします。
$i$ から $j$ への辺が存在するのは、$S_i$ の $\lfloor j/4 \rfloor$ 桁目の値の第 $j \bmod 4$ ビットが立っているとき、かつそのときに限ります。
最下位ビットを第 $0$ ビットとします。自己ループが存在することもあります。

例えば、$N=5$ で $S_0=\mathtt{A1}$ のとき、頂点 $0$ から出る辺の行き先は頂点 $1,3,4$ です。

@{lang.end}

## @{keyword.constraints}

- $1 \leq N \leq @{param.N_MAX}$
- $|S_i| = \lceil N/4 \rceil$
- $S_i \in \lbrace\mathtt{0},\ldots,\mathtt{9},\mathtt{A},\ldots,\mathtt{F}\rbrace^{\lceil N/4 \rceil}$

@{lang.en}

Unused high bits of the last digit of each row are zero.

@{lang.ja}

各行の最後の桁で使われない上位ビットはすべて $0$ です。

@{lang.end}

## @{keyword.input}

~~~
$N$
$S_0$
$S_1$
$\vdots$
$S_{N-1}$
~~~

## @{keyword.output}

@{lang.en}

Print the number $K$ of strongly connected components on the first line.
On each of the next $K$ lines, print the size $l$ of a component followed by its vertices.

@{lang.ja}

最初の行に強連結成分の個数 $K$ を出力してください。
続く $K$ 行には、各成分の頂点数 $l$ とその成分に含まれる頂点を以下の形式で出力してください。

@{lang.end}

~~~
$l$ $v_0$ $v_1$ $\ldots$ $v_{l-1}$
~~~

@{lang.en}

For every edge from $i$ to $j$, the line containing $i$ must not come after the line containing $j$.
If there are multiple valid outputs, print any of them.

@{lang.ja}

$i$ から $j$ への辺があるとき、$i$ を含む行が $j$ を含む行より後になってはいけません。
正しい出力が複数ある場合、どれを出力しても構いません。

@{lang.end}

## @{keyword.sample}

@{example.example_00}

@{example.example_01}
