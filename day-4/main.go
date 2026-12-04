package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

func solve(s string) int64 {
	n := len(s)

	for k := 1; k <= n; k++ {
		p := make([]byte, k)
		ok := true

		for i := 0; i < n; i++ {
			if s[i] == '?' {
				continue
			}

			j := i % k

			if p[j] == 0 {
				p[j] = s[i]
			} else if p[j] != s[i] {
				ok = false
				break
			}
		}

		if ok {
			return int64(k)
		}
	}

	return int64(n)
}

func main() {
	sc := bufio.NewScanner(os.Stdin)

	var total int64
	var sb strings.Builder

	for sc.Scan() {
		line := sc.Text()

		// Puzzle 1
		// total += solve(line)

		sb.WriteString(line)
	}

	// puzzle 1:
	// fmt.Println(total)

	fmt.Println(solve(sb.String()))
}
