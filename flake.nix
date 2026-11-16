{
  description = "FEH Simulator Development Environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/d5cc6833999746cffdfe0598f7bc801a57b887a9";
  };

  outputs = { self, nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };

      # Merge all X11, GL, and pkg-config files into a unified include/lib path
      devEnvFiles = pkgs.symlinkJoin {
        name = "dev-env-files";
        paths = with pkgs; [
          xorgproto
          libx11.dev
          libx11
          libxcursor.dev
          libxcursor
          libxrandr.dev
          libxrandr
          libxinerama.dev
          libxinerama
          libxi.dev
          libxi
          libxext.dev
          libxext
          libGL.dev
          libGL
        ];
      };

      fhsEnv = pkgs.buildFHSEnv {
        name = "feh-env";
        targetPkgs = pkgs: with pkgs; [
          gnumake
          git
          gcc
          gdb
          pkg-config
          glibc
          glibc.dev
          libx11
          libx11.dev
          libxcursor
          libxcursor.dev
          libxrandr
          libxrandr.dev
          libxinerama
          libxinerama.dev
          libxi
          libxi.dev
          libxext
          libxext.dev
          libGL
          libGL.dev
          fontconfig
          stdenv.cc.cc
          zlib
          qt5.qtbase
        ];
        profile = ''
          export CPATH="${devEnvFiles}/include:$CPATH"
          export LIBRARY_PATH="${devEnvFiles}/lib:${pkgs.glibc}/lib:$LIBRARY_PATH"
          export PKG_CONFIG_PATH="${devEnvFiles}/lib/pkgconfig:${devEnvFiles}/share/pkgconfig:$PKG_CONFIG_PATH"
        '';
        runScript = "bash";
      };
    in {
      devShells.${system}.default = pkgs.mkShell {
        packages = [ pkgs.git fhsEnv ];
        shellHook = ''
          echo "🚀 FEH Simulator dev shell loaded!"
          echo "Type 'feh-env' to enter the FHS build container."
        '';
      };
    };
}