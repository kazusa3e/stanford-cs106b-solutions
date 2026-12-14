{
  description = "Stanford CS106B development environment";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

  outputs =
    { nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
      llvm = pkgs.llvmPackages_21;
      cs106b = llvm.stdenv.mkDerivation {
        pname = "stanford-cs106b-library";
        version = "2021.1";
        src = ./CS106_2021.1/Library;

        nativeBuildInputs = [ pkgs.qt6.qmake ];
        buildInputs = [ pkgs.qt6.qtbase ];
        dontWrapQtApps = true;
        enableParallelBuilding = true;

        preConfigure = ''
          export XDG_DATA_HOME="$out"
        '';
        qmakeFlags = [
          "-spec"
          "linux-clang"
          "Library.pro"
        ];
        buildFlags = [ "all" ];
      };
      qtCreatorKit = pkgs.runCommand "cs106b-qtcreator-kit" { } ''
        settings="$out/QtProject/qtcreator"
        mkdir -p "$settings"
        printf '[General]\n' > "$out/QtProject/QtCreator.ini"
        sdk() { ${pkgs.qtcreator}/libexec/qtcreator/sdktool -s "$settings" "$@"; }
        clang=ProjectExplorer.ToolChain.Clang:cs106b
        abi=x86-linux-generic-elf-64bit
        sdk addTC --id "$clang-c" --language C --name "Nix Clang (C)" \
          --path ${llvm.stdenv.cc}/bin/clang --abi "$abi"
        sdk addTC --id "$clang-cxx" --language Cxx --name "Nix Clang (C++)" \
          --path ${llvm.stdenv.cc}/bin/clang++ --abi "$abi"
        sdk addQt --id cs106b-qt6 --name "Nix Qt 6" \
          --type Qt4ProjectManager.QtVersion.Desktop --qmake ${pkgs.qt6.qtbase}/bin/qmake
        sdk addKit --id cs106b-desktop --name "CS106B (Nix)" --devicetype Desktop \
          --Ctoolchain "$clang-c" --Cxxtoolchain "$clang-cxx" --qt cs106b-qt6 \
          --mkspec linux-clang --debuggerengine 1 --debugger ${pkgs.gdb}/bin/gdb
      '';
    in
    {
      packages.${system}.cs106b-library = cs106b;

      devShells.${system}.default = (pkgs.mkShell.override { inherit (llvm) stdenv; }) {
        name = "cs106b-clang";
        env = {
          CS106_LIBRARY_DIR = "${cs106b}/cs106";
          CS106_QTCREATOR_KIT = "${qtCreatorKit}";
        };

        buildInputs = with pkgs; [
          qt6.qtbase
          libglvnd
        ];

        packages = with pkgs; [
          gdb
          gnumake
          llvm.clang-tools
          openbox
          python3
          qtcreator
          tigervnc
          xauth
        ];
      };

      formatter.${system} = pkgs.nixfmt-tree;
    };
}
