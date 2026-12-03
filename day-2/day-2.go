package main

import "fmt"

func solvePart1(program string) int {
	colors := "roygbv"
	pos := 0
	total := 0

	for _, instruction := range program {
		target := 0

		for i, color := range colors {
			if byte(instruction) == byte(color) {
				target = i
				break
			}
		}

		distance := (target - pos + 6) % 6

		if distance == 0 {
			distance = 6
		}

		total += distance
		pos = target
	}

	return total
}

func solvePart2(program string) int {
	colors := "roygbv"
	freq := make([]int, 6)

	for _, ch := range program {
		for i, c := range colors {
			if byte(ch) == byte(c) {
				freq[i]++
				break
			}
		}
	}

	pos := 0
	total := 0

	for remaining := len(program); remaining > 0; remaining-- {
		bestDist := -1
		bestColor := -1

		for i := 0; i < 6; i++ {
			if freq[i] == 0 {
				continue
			}

			dist := (i - pos + 6) % 6

			if dist == 0 {
				dist = 6
			}

			if dist > bestDist {
				bestDist = dist
				bestColor = i
			}
		}

		total += bestDist
		pos = bestColor
		freq[bestColor]--
	}

	return total
}

func main() {
	var program string
	fmt.Scan(&program)

	part1 := solvePart1(program)
	part2 := solvePart2(program)

	fmt.Println("Part 1:", part1)
	fmt.Println("Part 2:", part2)
}
