package main

import (
	"bufio"
	"fmt"
	"os"
)

const (
	LOG = 17
	INF = int32(1_000_000_000) // Max possible path cost is 50,000 * 10,000 = 5e8
)

type Matrix [5][5]int32

func combine(target, a, b *Matrix, k int) {
	for x := 0; x < k; x++ {
		for y := 0; y < k; y++ {
			best := INF
			for z := 0; z < k; z++ {
				if a[x][z] < INF && b[z][y] < INF {
					if cost := a[x][z] + b[z][y]; cost < best {
						best = cost
					}
				}
			}
			target[x][y] = best
		}
	}
}

type FastScanner struct {
	r *bufio.Reader
}

func newFastScanner() *FastScanner {
	return &FastScanner{r: bufio.NewReaderSize(os.Stdin, 1<<20)}
}

func (fs *FastScanner) nextInt() int {
	c, err := fs.r.ReadByte()
	for err == nil && (c <= ' ') {
		c, err = fs.r.ReadByte()
	}
	if err != nil {
		return 0
	}
	neg := false
	if c == '-' {
		neg = true
		c, _ = fs.r.ReadByte()
	}
	val := 0
	for c >= '0' && c <= '9' {
		val = val*10 + int(c-'0')
		c, err = fs.r.ReadByte()
		if err != nil {
			break
		}
	}
	if neg {
		return -val
	}
	return val
}

func main() {
	in := newFastScanner()
	out := bufio.NewWriterSize(os.Stdout, 1<<20)
	defer out.Flush()

	k := in.nextInt()
	n := in.nextInt()
	m := in.nextInt()
	o := in.nextInt()

	numLayers := (n-1)/k + 1
	dp := make([][LOG]Matrix, numLayers)

	// Initialize base layer transitions to INF
	for i := 0; i < numLayers; i++ {
		for x := 0; x < k; x++ {
			for y := 0; y < k; y++ {
				dp[i][0][x][y] = INF
			}
		}
	}

	// Read directed edges between adjacent layers
	for i := 0; i < m; i++ {
		a := in.nextInt()
		b := in.nextInt()
		t := int32(in.nextInt())
		layer := a / k
		if t < dp[layer][0][a%k][b%k] {
			dp[layer][0][a%k][b%k] = t
		}
	}

	// Precompute binary jumping table
	for j := 1; j < LOG; j++ {
		step := 1 << (j - 1)
		span := 1 << j
		for i := 0; i+span < numLayers; i++ {
			combine(&dp[i][j], &dp[i][j-1], &dp[i+step][j-1], k)
		}
	}

	// Process queries
	var ans, tmp Matrix
	for q := 0; q < o; q++ {
		a := in.nextInt()
		b := in.nextInt()
		la, lb := a/k, b/k

		if la > lb {
			fmt.Fprintln(out, -1)
			continue
		}

		// Initialize ans to min-plus identity matrix
		for x := 0; x < k; x++ {
			for y := 0; y < k; y++ {
				if x == y {
					ans[x][y] = 0
				} else {
					ans[x][y] = INF
				}
			}
		}

		diff := lb - la
		curr := la
		for j := 0; j < LOG; j++ {
			if (diff>>j)&1 == 1 {
				combine(&tmp, &ans, &dp[curr][j], k)
				ans = tmp
				curr += 1 << j
			}
		}

		res := ans[a%k][b%k]
		if res >= INF {
			fmt.Fprintln(out, -1)
		} else {
			fmt.Fprintln(out, res)
		}
	}
}
