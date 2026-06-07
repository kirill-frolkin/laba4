package main

import (
	"fmt"
)

func main() {
	var numGroups int
	fmt.Print("Введите количество групп избирателей: ")
	fmt.Scan(&numGroups)

	candidates := []string{"A", "B", "C"}
	counts := make([]int, numGroups)
	ballots := make([][]int, numGroups)

	for i := 0; i < numGroups; i++ {
		fmt.Printf("Группа %d. Количество человек: ", i+1)
		fmt.Scan(&counts[i])

		fmt.Print("Введите приоритеты (0 для A, 1 для B, 2 для C) через пробел: ")
		groupVotes := make([]int, 3)
		for j := 0; j < 3; j++ {
			fmt.Scan(&groupVotes[j])
		}
		ballots[i] = groupVotes
	}

	// Метод Борда
	scores := make([]int, 3)
	for i := 0; i < numGroups; i++ {
		for pos := 0; pos < 3; pos++ {
			candidateIdx := ballots[i][pos]
			scores[candidateIdx] += counts[i] * (2 - pos)
		}
	}

	fmt.Println("\n--- РЕЗУЛЬТАТЫ ---")
	fmt.Printf("Баллы Борда: A:%d B:%d C:%d\n", scores[0], scores[1], scores[2])

	// Метод Кондорсе
	totalVoters := 0
	for _, c := range counts {
		totalVoters += c
	}

	winnerIdx := -1
	for i := 0; i < 3; i++ {
		isCondorcet := true
		for j := 0; j < 3; j++ {
			if i == j {
				continue
			}
			wins := 0
			for k := 0; k < numGroups; k++ {
				posI, posJ := -1, -1
				for p := 0; p < 3; p++ {
					if ballots[k][p] == i {
						posI = p
					}
					if ballots[k][p] == j {
						posJ = p
					}
				}
				if posI < posJ {
					wins += counts[k]
				}
			}
			// Победитель должен набрать строго больше половины голосов
			if wins <= totalVoters/2 {
				isCondorcet = false
				break
			}
		}
		if isCondorcet {
			winnerIdx = i
			break
		}
	}

	if winnerIdx != -1 {
		fmt.Printf("Победитель Кондорсе: %s\n", candidates[winnerIdx])
	} else {
		fmt.Println("Победитель Кондорсе: Нет (парадокс)")
	}
}
