{
  description = "FEH Simulator Development Environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/d5cc6833999746cffdfe0598f7bc801a57b887a9";
  };

  outputs = { self, nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
    in {
      devShells.${system}.default = (pkgs.buildFHSEnv {
        name = "feh-simulator-env";
        targetPkgs = pkgs: with pkgs; [
          gnumake
          git
          gcc
          gdb
          # Updated non-deprecated X11 library names
          libx11
          libxcursor
          libxrandr
          libxinerama
          libxi
          libxext
          libGL
          fontconfig
          stdenv.cc.cc
          zlib
          qt5.qtbase
        ];
        runScript = "bash";
      }).env;
    };
}