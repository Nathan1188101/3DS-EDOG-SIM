# 3DS-EDOG-SIM

Porting my **Evolutionary Dynamics on Graphs (EDOG) simulation** from desktop C++/SFML to the **Nintendo 3DS** as homebrew, using devkitPro's toolchain.

> **Status: learning phase.** I'm working through the devkitPro/libctru examples to understand the hardware and toolchain before starting the actual port. Nothing here is the simulation yet.

The original desktop version (C++/SFML, with an integrated LLM assistant) lives here:
**[Evolutionary-Dynamics-on-Graphs-Interactive-Simulation](https://github.com/Nathan1188101/Evolutionary-Dynamics-on-Graphs-Interactive-Simulation)**

---

## Why

- It's fun, and I have homebrewed 3DS units to run it on.
- It's a hands-on way to learn **embedded-style C++**: constrained hardware, cross-compiling for ARM, debugging without desktop tooling, and working with a microkernel OS (Horizon) instead of a full desktop OS.

## The plan

The 3DS's two screens map well to the sim:

| Screen | Role |
|---|---|
| **Bottom (touchscreen, 320×240)** | Place, delete and wire up nodes and edges with the stylus |
| **Top** | Render the running simulation (Moran birth–death process on the graph) |

## Roadmap

- [x] Install devkitPro and the 3DS toolchain (`dkp-pacman`)
- [x] Build and run the libctru examples in the Azahar emulator
- [x] Draw a bitmap straight to a screen's framebuffer (handling the 3DS's BGR byte order and rotated screens)
- [ ] Read touchscreen input and draw simple shapes on the bottom screen
- [ ] Render with citro2d/citro3d instead of writing to the framebuffer directly
- [ ] Port the graph engine (nodes, edges, Moran stepping) away from SFML
- [ ] Stylus-driven graph editing on the bottom screen, live sim on the top screen
- [ ] Test on real hardware

## Toolchain

| Piece | What it does |
|---|---|
| **devkitARM** | GCC cross-compiler for ARM, plus binutils, newlib (C runtime for non-desktop targets) and a GDB port for remote debugging |
| **libctru** | Low-level 3DS library: system services, input, framebuffers, and thin wrappers over kernel calls (e.g. `svcCreateThread`) |
| **citro3d / citro2d** | Open-source graphics libraries that build GPU command lists for the 3DS's PICA200 GPU |
| **dkp-pacman** | devkitPro's package manager (their build of Arch's pacman) |
| **Azahar** | 3DS emulator used for testing |

## Hardware notes

Some things worth knowing about the target, which shape how the port has to be written:

- **CPU:** original 3DS has a dual-core **ARM11 MPCore at 268 MHz**, with one core reserved for the system, leaving one for apps. The New 3DS has a quad-core ARM11 at 804 MHz, with three cores for apps. The desktop sim's per-frame work has to fit in a much smaller budget.
- **GPU:** DMP **PICA200**, a low-power embedded GPU on the same SoC as the ARM11.
- **Screens are mounted rotated 90°**, so a framebuffer is really a portrait image on its side. The bottom screen's 320×240 framebuffer is laid out as 240×320 in memory.
- **Byte order is BGR, not RGB**, so images have to be converted (and rotated) before being copied into a framebuffer.
- **User mode vs. kernel mode:** homebrew apps run unprivileged in user mode and request hardware access from the Horizon kernel via `svc` (supervisor call) instructions.

## Building

Requires [devkitPro](https://devkitpro.org/wiki/Getting_Started) with the 3DS packages:

```sh
sudo dkp-pacman -Syu
sudo dkp-pacman -S 3ds-dev
```

Then, from the repo root:

```sh
make
```

This produces a `.3dsx` you can open in **Azahar** or run on a homebrewed 3DS through the Homebrew Launcher.

## Credits

Some code in `source/` and `old/` follows the [devkitPro 3DS examples](https://github.com/devkitPro/3ds-examples) while I learn the platform.
