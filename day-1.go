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

func main() {
	var x int
	ids := make(map[int]int)

	for i := 0; i < 1999; i++ {
		fmt.Scan(&x)
		if value, exists := ids[x]; exists {
			ids[x] = value + 1
		} else {
			ids[x] = 1
		}
	}
	sorted := sortByValueDesc(ids) // puzzle - 1 anwser
	//	sorted := sortByValueAsc(ids) // uncomment for puzzle - 2
	value := sorted[0].Key * sorted[1].Key * sorted[2].Key
	fmt.Print(value)
}

func sortByValueDesc(m map[int]int) []Entry {
	items := make([]Entry, 0, len(m))
	for k, v := range m {
		items = append(items, Entry{Key: k, Value: v})
	}

	slices.SortFunc(items, func(a, b Entry) int {
		if c := cmp.Compare(b.Value, a.Value); c != 0 {
			return c
		}
		return cmp.Compare(a.Key, b.Key)
	})

	return items
}
func sortByValueAsc(m map[int]int) []Entry {
	items := make([]Entry, 0, len(m))
	for k, v := range m {
		items = append(items, Entry{Key: k, Value: v})
	}

	slices.SortFunc(items, func(a, b Entry) int {
		if c := cmp.Compare(a.Value, b.Value); c != 0 {
			return c
		}
		return cmp.Compare(a.Key, b.Key)
	})

	return items
}
