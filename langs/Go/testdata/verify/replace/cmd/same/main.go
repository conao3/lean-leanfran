package main

import (
	"errors"
	"fmt"
	"math/big"
	"os"

	"fixture.test/replace/same"
	"fixture.test/replace/user"
	"github.com/conao3/leanfran-go"
)

func must[T any](v T, err error) T {
	if err != nil {
		panic(err)
	}
	return v
}

func exclusive() error {
	point := same.Value.NewPoint(same.Point{X: 1, Y: 2})
	same.Handle.Manhattan(point.Borrow())
	same.Handle.ManhattanTwice(point.Borrow())
	same.Handle.FlipBoth(point.Borrow())
	same.Handle.Flip(point.Borrow())
	if !point.IsExclusive() || same.Value.ReadPoint(point) != (same.Point{X: 1, Y: 2}) {
		return errors.New("a borrowed structure is not exclusive")
	}
	flipped := same.Handle.FlipTwice(point.Take())
	if !flipped.IsExclusive() {
		return errors.New("a structure that a bridge took is not exclusive")
	}
	list := same.Value.NewArrayInt64([]int64{7, 8})
	same.Handle.FirstTwice(list.Borrow(), same.Value.NewInt64(1).Take())
	same.Handle.FirstIntTwice(list.Borrow(), same.Value.NewInt64(1).Take())
	if !list.IsExclusive() {
		return errors.New("a borrowed array is not exclusive")
	}
	return nil
}

func main() {
	fmt.Println(same.SumTo(10), same.Twice(10), same.Ten(), same.Sums([]uint64{1, 2, 3}), user.Total(10))
	fmt.Println(same.FirstOr([]int64{7, 8}, 1), same.FirstTwice(nil, 1), user.First(nil))
	fmt.Println(same.Manhattan(same.Point{X: 3, Y: 4}), same.ManhattanTwice(same.Point{X: 3, Y: 4}))
	fmt.Println(same.Flip(same.Point{X: 3, Y: 4}), same.FlipTwice(same.Point{X: 3, Y: 4}), same.FlipBoth(same.Point{X: 3, Y: 4}))
	fmt.Println(must(same.Greet("ルーン")), must(same.GreetTwice("a")))
	fmt.Println(must(same.Pick(true, "a", "b")), must(same.PickTwice("a", "b")))
	fmt.Println(same.Halves(1, 2), same.HalvesTwice(1, 2))
	fmt.Println(same.Checked(1), same.CheckedTwice(1))
	fmt.Println(same.FirstInt([]int64{7}, 1), same.FirstIntTwice(nil, 1))
	fmt.Println(must(same.Rename("a")), must(same.RenameTwice("b")))
	fmt.Println(same.IsSmall(5), same.IsSmall(50), same.Limit(), same.LimitTwice(), same.Motto(), same.MottoTwice())
	fmt.Println(must(same.SameBoth(1, "a")), same.Scaled(2, 3), same.ScaledTwice(2))
	wide := new(big.Int).Lsh(big.NewInt(1), 70)
	fmt.Println(must(same.Wide(wide)), must(same.WideTwice(new(big.Int).Rsh(wide, 1))), same.Optional(nil), same.OptionalNone())
	fmt.Println(must(same.SmallValue(same.Small{N: 5})))
	_, err := same.SmallValue(same.Small{N: 50})
	var invalid *leanfran.ValidationError
	fmt.Println(errors.As(err, &invalid))
	if err := exclusive(); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
