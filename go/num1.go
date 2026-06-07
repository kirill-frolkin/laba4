package main

import (
	"fmt"
	"math"
)

// Исходная функция
func f(x float64) float64 { return math.Cos(x) - math.Pow(x-1, 2) }

// Производная для метода Ньютона
func df(x float64) float64 { return -math.Sin(x) - 2*(x-1) }

// Функция для итераций: x = x + lambda*f(x)
func g(x float64) float64 { return x + 0.3*f(x) }

func main() {
	eps := 1e-4

	// 1. Метод половинного деления
	fmt.Println("--- Метод половинного деления ---")
	a, b := 1.0, 2.0
	fmt.Printf("%-5s %-15s %-15s %-15s\n", "N", "an", "bn", "bn-an")
	for n := 0; (b-a) > eps && n < 50; n++ {
		mid := (a + b) / 2
		fmt.Printf("%-5d %-15.6f %-15.6f %-15.6f\n", n, a, b, b-a)
		if f(a)*f(mid) < 0 {
			b = mid
		} else {
			a = mid
		}
	}

	// 2. Метод Ньютона
	fmt.Println("\n--- Метод Ньютона ---")
	xN := 1.2
	fmt.Printf("%-5s %-15s %-15s %-15s\n", "N", "Xn", "Xn+1", "diff")
	for n := 0; n < 50; n++ {
		next := xN - f(xN)/df(xN)
		diff := math.Abs(next - xN)
		fmt.Printf("%-5d %-15.6f %-15.6f %-15.6f\n", n, xN, next, diff)
		if diff < eps {
			break
		}
		xN = next
	}

	// 3. Метод простых итераций
	fmt.Println("\n--- Метод простых итераций ---")
	xI := 1.2
	fmt.Printf("%-5s %-15s %-15s %-15s\n", "N", "Xn", "Xn+1", "diff")
	for n := 0; n < 50; n++ {
		next := g(xI)
		diff := math.Abs(next - xI)
		fmt.Printf("%-5d %-15.6f %-15.6f %-15.6f\n", n, xI, next, diff)
		if diff < eps {
			break
		}
		xI = next
	}
}
