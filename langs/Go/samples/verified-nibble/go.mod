module example.com/verified-nibble

go 1.26

require github.com/conao3/leanfran-go v0.27.1

replace github.com/conao3/leanfran-go => ../..

tool github.com/conao3/leanfran-go/cmd/leanfran-go
