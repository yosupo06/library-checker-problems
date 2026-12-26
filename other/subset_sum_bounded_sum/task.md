## @{keyword.statement}

@{lang.en}
You are given a sequence of positive integers $A _ 0, A _ 1, \ldots, A _ {N-1}$.
Let $T = \sum _ {i=0}^{N-1} A _ i$.

For each integer $t$ from $0$ through $T$, determine whether there exists a subset $I \subseteq \lbrace 0,1,\ldots,N-1 \rbrace$ such that $\sum _ {i \in I} A _ i = t$.
@{lang.ja}
整数 $N$ と長さ $N$ の正整数列 $A = (A _ 0, A _ 1, \ldots, A _ {N-1})$ が与えられる。

$T = \sum _ {i=0}^{N-1} A _ i$ とする。

$t = 0, 1, \ldots, T$ について、 $\sum _ {i \in I} A _ i = t$ を満たす部分集合 $I \subseteq \lbrace 0, 1, \ldots, N-1 \rbrace$ が存在するか判定せよ。
@{lang.end}

## @{keyword.constraints}

@{lang.en}
- All input values are integers.
- $1 \leq N \leq @{param.N_MAX}$
- $1 \leq A _ i \quad (0 \leq i < N)$
- $T \leq @{param.T_MAX}$
@{lang.ja}
- 入力はすべて整数である。
- $1 \leq N \leq @{param.N_MAX}$
- $1 \leq A _ i \quad (0 \leq i < N)$
- $T \leq @{param.T_MAX}$
@{lang.end}

## @{keyword.input}

```
$N$
$A _ 0$ $A _ 1$ $\ldots$ $A _ {N-1}$
```

## @{keyword.output}

@{lang.en}
Print a binary string $S = s _ 0 s _ 1 \cdots s _ T$ of length $T+1$.
Its $t$-th character (zero-based) must be `1` if such a subset exists for $t$, and `0` otherwise.
@{lang.ja}
長さ $T+1$ の `01` 文字列 $S = s _ 0 s _ 1 \cdots s _ T$ を出力せよ。
各 $t$ について、条件を満たす部分集合が存在するならば $s _ t$ を `1`、そうでなければ `0` とせよ。
@{lang.end}

## @{keyword.sample}

@{example.example_00}

@{example.example_01}
