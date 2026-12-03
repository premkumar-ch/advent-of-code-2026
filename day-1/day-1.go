package main

import (
	"cmp"
	"fmt"
	"slices"
)

type Entry struct {
	Key   int
	Value int
}

func readInput() map[int]int {
	var x int
	ids := make(map[int]int)

	for i := 0; i < 1999; i++ {
		fmt.Scan(&x)
		ids[x]++
	}

	return ids
}

func sortByValue(m map[int]int, descending bool) []Entry {
	items := make([]Entry, 0, len(m))

	for k, v := range m {
		items = append(items, Entry{Key: k, Value: v})
	}

	slices.SortFunc(items, func(a, b Entry) int {
		if descending {
			if c := cmp.Compare(b.Value, a.Value); c != 0 {
				return c
			}
		} else {
			if c := cmp.Compare(a.Value, b.Value); c != 0 {
				return c
			}
		}

		return cmp.Compare(a.Key, b.Key)
	})

	return items
}

func solvePart1(ids map[int]int) int {
	sorted := sortByValue(ids, true)

	return sorted[0].Key * sorted[1].Key * sorted[2].Key
}

func solvePart2(ids map[int]int) int {
	sorted := sortByValue(ids, false)

	return sorted[0].Key * sorted[1].Key * sorted[2].Key
}

func main() {
	ids := readInput()

	fmt.Println("Puzzle 1:", solvePart1(ids))
	fmt.Println("Puzzle 2:", solvePart2(ids))
}
