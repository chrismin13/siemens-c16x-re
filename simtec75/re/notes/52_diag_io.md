# 52: Tester services, analog inputs, ports and SPI (package 48)

Rows: `symbols/48_diag_io.tsv` (79 targets, 2 rows from outside). Everything read in the disassembly; where a row says
"nothing reads it", the raw program bytes were searched too, because parts of the interrupt code are missing from the
`decomp/` listings (09df76 to 09f04e, 0a007a to 0a0608).

## How it fits together

- **Analog inputs.** The converter scans channels 15 to 0 and the hardware copies each result to RAM. The 1 ms tick `0a1ac8`
  points the copy back to the start, checks that channel 14 is fresh and decides KL15 on or off (5.9 V / 3.9 V, 10 samples
  each). Extra readings go in between through `0xF9CC` (`09ddfa`): knock chip, channels 1 and 3.
- **SPI bus.** Four chips share it: knock chip, monitoring chip, output drivers A and B. A caller sets a bit in `0xFDEA` and
  triggers CC20; `0a1722` serves the highest bit. Three tables of four addresses each: start `0x936CA`, end `0x936D2`,
  error `0x936DA`.
- **Driver chips A and B** use the same code twice. Every 10 ms the 16 wanted outputs go out and 2 status bits per output come
  back. The diagnosis bit numbers are not the output numbers (row `094db4`).
- **Switch inputs.** `096252` makes filtered copies, but almost nobody uses them: `0b4d7e` reads the pins itself.
- **Tester.** CAN 0x7E0, 0x7DF, 0x101 and 0x102 all end in `0ad5cc`; 0x7E8 answers, 0x5E8 carries data frames. 0x488 and
  0x490 are the separate Car Pass path (`0b20e6`).

## Smaller facts

| Row | What it does | Proof |
|---|---|---|
| `0cedb` | counts up, reset after 200 ms | `0a1c06`, `0a1c0e` |
| `0f9cc` | entry = 15 - bit | `09de28` to `09de46` |
| `0963b8` | driver words 0 = all off | `0963ba` to `09648e` |
| `096494` | CC20IC | `0964ac` |
| `09c5f0`, `09c604` | `io_pump_test_irq_init`, `_stop`: timer of the pump relay test | `0da732` to `0da742`, `0a2620` |
| `0ade3e` | `diag_tester_timeout_cb`: time-out after 5 s without tester | pointer `0x92E04`; $20 goes to `0d8fb2` |
| `0b7faa` | table 0x914E8 | `0b7fc2` |
| `0b8812` | flags at D0D2 | `0b8816` |
| `0b9a3c` | count 10, so 9 further key cycles | `0b9a5a`, `0df2ca`, `0ddf76` |
| `094db4` | all outputs, except injectors with a make-up pulse | `09f634`, `09f700`, `09f7cc`, `09f898` |
| `094e96`, `094f2a`, `095a84`, `095b18` | once at start, result never read | `094c7c`, `094888` |
| `0b7766` | faults present now | `0b7784`, row `0fd9e` |
| `0e73a` | only while the after-start enrichment runs, then frozen | `0d655c`, `0d65c8` |
| `0fd4a` bit 14 | automated gearbox only, 0 on this car | `0bab52` to `0bab64` |

`0x935B0` and `0x936CA` are proven entry by entry.

## Worth knowing

- **$AE 14 (lambda heater test) leaves the heaters off.** Its flag `FD48.14` blocks the normal heater control and is cleared
  only at the start of the same test. The next engine start sets both heaters to 0 and they stay there. After this test,
  ignition off and wait until the ECU has powered down before driving.
- **$AE 31 and 32 (lowest idle speed) are stored** and outlive the test; value x 16 rpm, 780 to 1488. They would raise the idle
  of any calibration.
- **`0xE73A` freezes when the after-start fade map (`0x73509`, `0x735A5`) reaches 0.** A map that ends before 200 events would
  leave the spark efficiency (`0x70562`) and before 100 the spark path (`0x7055A`) waiting. Stock ends at 750 and 2500.

## Open

- `0d54ba`: what pin P8.2 drives. The program only shows "low with the ignition on". Trace it on the spare ECU board.
