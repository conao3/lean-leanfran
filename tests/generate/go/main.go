package main

import (
	"math/big"

	"example.com/shapes/contract"
	external "example.com/shapes/external/choice"
	"example.com/shapes/external/deep"
	"example.com/shapes/external/inner"
	"example.com/shapes/external/settings"
	"example.com/shapes/generated/area"
	"example.com/shapes/generated/choice"
	"example.com/shapes/generated/nested"
	"example.com/shapes/generated/report"
	"example.com/shapes/generated/same"
	"example.com/shapes/generated/shapes"
)

func main() {
	for _, n := range []uint64{0, 255, 256} {
		value, err := contract.Finite(n)
		if (err == nil) != (n < 256) || (err == nil && value != n) {
			panic("Fin 256")
		}
	}
	for _, n := range []int64{0, 1, 4, 7, 8} {
		for _, label := range []string{"猫猫猫", "abcd"} {
			_, err := contract.Checked(contract.Ticket{Count: big.NewInt(n), Label: label})
			if (err == nil) != (n > 0 && n <= 7 && n != 4 && label != "abcd") {
				panic("Ticket invariant")
			}
		}
	}
	point := shapes.Point{X: big.NewInt(1), Y: big.NewInt(2)}
	template := shapes.Template{Seed: shapes.AreaSeed{Point: point}}
	rect, _ := area.Place(template.Seed)
	_, _ = report.Total([]report.Line{{Origin: point, Size: rect}})
	_ = area.Count(shapes.Counter{Value: 4})
	_ = area.ShapeCount(shapes.Shapes{Count: 6})

	var status shapes.Status = report.Status(area.Packet(shapes.StatusReady()))
	_ = status
	_ = report.Boolean(report.ShapesPacketBool{Payload: true})
	_ = report.Grams(area.Weigh(7))

	var mainFlag choice.Flag = area.MainFlag(choice.Flag{Enabled: true})
	var externalFlag external.Flag = report.ExternalFlag(external.Flag{Enabled: true})
	var setting settings.Level = report.Setting(settings.Level{Value: 3})
	_, _, _ = mainFlag, externalFlag, setting

	var into inner.Point
	into, _ = nested.Into(deep.Point{X: big.NewInt(1)})
	var out deep.Point
	out, _ = nested.Out(into)
	_ = out
	_, _ = same.Same(big.NewInt(1))
	_, _ = same.Twice(big.NewInt(1))
}
