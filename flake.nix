{
  description = "OS in 1000 lines development shell";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let
      systems = [
        "x86_64-linux"
        "aarch64-linux"
        "x86_64-darwin"
        "aarch64-darwin"
      ];

      forAllSystems = nixpkgs.lib.genAttrs systems;
    in
    {
      devShells = forAllSystems (system:
        let
          pkgs = import nixpkgs {
            inherit system;
          };

	opensbi-riscv32 = pkgs.fetchurl {
		url = "https://github.com/qemu/qemu/raw/v8.0.4/pc-bios/opensbi-riscv32-generic-fw_dynamic.bin";

		hash = "sha256-PeksSsWssJpOhnjOcwSR2f8BfBdmnGf0qRiPSAxvrUI=";
	      };
        in
        {
          default = pkgs.mkShell {
	  packages = [
	    pkgs.qemu
	    pkgs.gnumake
	    pkgs.curl

	    pkgs.llvmPackages.clang-unwrapped
	    pkgs.llvmPackages.lld
	    pkgs.llvmPackages.llvm
	  ];

            shellHook = ''
          export OPENSBI="${opensbi-riscv32}"

          echo "OS in 1000 lines dev shell"
          echo "OPENSBI=$OPENSBI"

          if command -v qemu-system-riscv32 >/dev/null; then
            echo "OK: qemu-system-riscv32 found"
          else
            echo "WARNING: qemu-system-riscv32 not found"
          fi

          if clang -print-targets | grep -q riscv32; then
            echo "OK: clang supports riscv32"
          else
            echo "WARNING: clang does not show riscv32 target"
          fi

	  echo "clang = $(command -v clang)"
	  echo "lld   = $(command -v ld.lld)"
	  '';
          };
        });
    };
}
