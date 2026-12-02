package main

import (
	"fmt"

	"fixture.test/replace/types"
)

func main() {
	fmt.Println(types.Double(types.Amount{Value: 1, Notes: []string{"a"}}))
	fmt.Println(types.Quadruple(types.Amount{Value: 1}))
	fmt.Println(types.Next(types.ColorRed()) == types.ColorGreen(), types.Again(types.ColorRed()) == types.ColorGreen())
	fmt.Println(types.Half(1), types.Quarter(1))
	fmt.Println(types.FirstText([]string{"a"}, "b"))
	fmt.Println(types.FirstTexts([]string{"a"}, "b"))
}
