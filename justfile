default:
    @just --list

make:
    nix develop --command feh-env -c make

build:
    nix develop --command feh-env -c make


# Run the FEH simulator
run *args:
    #!/usr/bin/env fish

    set BUILD false

    for arg in {{args}}
        switch $arg
            case build
                set BUILD true
            case '*'
                echo "Unknown argument: $arg"
                exit 1
        end
    end

    if test "$BUILD" = true
        nix develop --command feh-env -c make
    end

    ./game.out