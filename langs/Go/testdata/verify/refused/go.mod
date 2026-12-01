module fixture.test/refused

go 1.26

require (
	fixture.test/ext v0.0.0
	github.com/conao3/leanfran-go v0.15.0
)

replace fixture.test/ext => ./ext

tool github.com/conao3/leanfran-go/cmd/leanfran-go
