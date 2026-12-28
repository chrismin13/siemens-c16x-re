#!/usr/bin/env python3
"""Decode Simtec 75 (Z16XER engine ECU) HS-CAN captures into named time series (CSV).

Reads the candump-style logs written by `tools.ecu_log` ("(epoch) hscan ID#DATA [TX]" plus
"# ..." note lines) and decodes:

* GMLAN `$AA` DPID frames on 0x5E8 (first byte = DPID number, 7 data bytes). The layouts below
  come from the firmware (O758301C): the predefined DPID table at 0x915F6 lists, per DPID, the
  GMLAN PIDs that fill it, and the PID read switch at 0x0CC570 gives each PID's RAM source and
  scaling. See ecu/simtec75/re/notes/05_0aa.md for the source addresses.
* OBD mode 01 replies on 0x7E8 (`41 pid ...`). In this firmware they are made by the same PID
  switch, so they share sources with DPID bytes (OBD 11 = DPID 14 byte 1, OBD 49 = DPID 13 byte 1, ...).
* GMLAN `$23` ReadMemoryByAddress replies (`63 a2 a1 a0 data...`, 24-bit address), as
  `mem_<addr>` big-endian words (or bytes when one byte was read).

Usage:
    python3 -m tools.dpid_decode traces/2026-12-07_ecu/revdrop2.log > out.csv
    python3 -m tools.dpid_decode LOG --from 110 --to 125            # seconds after the first frame
    python3 -m tools.dpid_decode LOG --from 1796596810 --to 1796596820   # absolute epoch
    python3 -m tools.dpid_decode LOG --cols rpm,pedal,throttle,obd_   # substring filter on names
    python3 -m tools.dpid_decode LOG --resample 0.1                 # one row every 100 ms (held values)
    python3 -m tools.dpid_decode --list                             # print all column names + meaning

Without --resample, one row is written per decoded frame, with every other column holding its
last value (empty until first seen). Only the standard library is used.
"""
import argparse
import csv
import re
import sys

DPID_ID, ECU_TX, ECU_RX = 0x5E8, 0x7E0, 0x7E8


# ---------------------------------------------------------------- scalings
def u8(d, o):
    return d[o]


def s8(d, o):
    return d[o] - 256 if d[o] > 127 else d[o]


def u16(d, o):
    return d[o] << 8 | d[o + 1]


def u24(d, o):
    return d[o] << 16 | d[o + 1] << 8 | d[o + 2]


def pct(d, o):
    return round(d[o] * 100 / 255, 2)


def temp(d, o):  # OBD-style temperature byte (A - 40 degC)
    return d[o] - 40


def hexb(d, o):
    return f"{d[o]:02X}"


# Each field: (byte offset in the 7 data bytes after the DPID number, column name, decoder, meaning)
# Byte offsets are 1-based like the frame: frame[0] = DPID number, frame[1..7] = data.
DPIDS = {
    0x01: [
        (1, "config_word", u16, "PID 1905 = 0xE67E v_config_word (DID 0x2E coding word)"),
        (3, "can_netcfg", u16, "PID 1906 = 0xD154 v_can_netcfg (NVM +0xA2: TCM/ABS/etc.)"),
        (5, None, None, "PID E1FF = 0"),
        (6, "fd48_8", u8, "PID 1940 = bit 1 is 0xFD48.8"),
        (7, "flags_190a", hexb, "PID 190A: b0 0x3D00!=0xFF, b1 FD74.6, b2 FD36.12, b3 FD48.6, b5 FD48.7, b7 E49E.7"),
    ],
    0x02: [
        (1, "imm_cc9e", hexb, "PID 1907 = RAM 0xCC9E immobiliser state byte (written by imm_ functions 0b0fee..0b1f80)"),
        (2, "imm_cc9d", hexb, "PID 1908 = RAM 0xCC9D immobiliser status byte"),
        (3, "imm_cc9c", hexb, "PID 193E = RAM 0xCC9C immobiliser (challenge/response) byte"),
        (4, "imm_cc9b", hexb, "PID 193F = RAM 0xCC9B immobiliser byte"),
        (5, None, None, "PID E1FF = always 0 (filler)"),
        (6, "cru_bits", hexb, "PID 1915 cruise bits: b0/b1 stalk A/B (0xC7DD), b2 cancel or main-off, "
                              "b3 brake light 0xFD40.8, b4 brake test 0xFD40.9, b5 clutch 0xFD40.7, "
                              "b6 speed inside cruise window (cal 0x7088C < 0xD1AC < cal 0x7088A), b7 cruise controlling"),
        (7, "cru_c7c0", hexb, "PID 2021 = RAM 0xC7C0 (cruise state, written by cru_task)"),
    ],
    0x03: [
        (1, "fan_c806", hexb, "PID 190B = RAM 0xC806 radiator fan: b0-b3 relay outputs, b4 = stage 1, b5 = stage 2 (higher bits = after-run stages)"),
        (2, None, None, "PID 1915 cruise bits (same as DPID 02 byte 6)"),
        (3, "fd9a_lo", hexb, "PID 1913 = low byte of flag word 0xFD9A: b0 A/C compressor relay, b1 A/C request (0ae5f2..0aefc6)"),
        (4, "flags_1914", hexb, "PID 1914: b0 trans mode 1/2 and 0xC77F in 9/10, b1 any of 0xFD2E.9-12, b2 0xFD30.3, "
                                "b3 0xFD2E.15, b4 0xFD30.13, b5 0xFD6A.15, b6 0xFD32.13 (CAN/network status bits)"),
        (5, "ca78", hexb, "PID 193A = RAM 0xCA78"),
        (6, "cb28", hexb, "PID 193B = RAM 0xCB28 (also DPID 05 byte 6)"),
        (7, "sw_c7e2", hexb, "PID 193C = RAM 0xC7E2 debounced switch inputs (io_switch_inputs_debounce)"),
    ],
    0x04: [
        (1, "flags_190c", hexb, "PID 190C: b0 ignition on (0xFD8A.11), b1 main relay (0xFDCC.9), b2 fuel pump on (0xFDE8.14), b3 0xFD8C.6, b4 !(0xFDBE.0|.1), "
                                "b5 !0xFDC4.4, b6 !0xFDC2.9 (when 0xFDC2.13), b7 0xFD76.10"),
        (2, "flags_190d", hexb, "PID 190D: b0 0xFD3E.12, b1 0xFD28.13, b2 any CAN offset 0xCA5A..D != 0x80, b3 0xFDBE.5, "
                                "b4 0xE6B4 > 0, b5 0xFD7C.3, b7 0xD3EA == 2"),
        (3, "flags_190e", hexb, "PID 190E: b0 0xF460.0, b2 0xFD26.8, b3 0xFDBE.5, b4 0xFDC2.14"),
        (4, "flags_190f", hexb, "PID 190F: b0 !0xF654.2, b1 0xF4F8 > cal 0x70840, b4 0xD6C8 not 0/5, b5 0xF56E in 2/4"),
        (5, "cae1", hexb, "PID 1910 = RAM 0xCAE1 (written by idle_target_rpm)"),
        (6, "flags_1911", hexb, "PID 1911: b0 0xFD7A.0, b1 0xFD58.9, b2/b3 stored fault with readiness/test bits, "
                                "b4 0xFDC2.0, b5 0xFD78.15, b6/b7 stored fault requesting MIL (symptom flags bit1/bit4)"),
        (7, "limp_1912", hexb, "PID 1912 from E-gas limp level 0xC804: b0 level&3, b1 level bit4, b2 bit3, b3 bit5, "
                               "b4 limp active, b5 a stored fault has bit3 in its config"),
    ],
    0x05: [
        (1, "cb23", hexb, "PID 1934 = RAM 0xCB23 (block 0xCB23..0xCB29 written by 0cba82)"),
        (2, "cb24", hexb, "PID 1935 = RAM 0xCB24"),
        (3, "cb25", hexb, "PID 1936 = RAM 0xCB25"),
        (4, "cb26", hexb, "PID 1937 = RAM 0xCB26"),
        (5, "cb27", hexb, "PID 1938 = RAM 0xCB27"),
        (6, None, None, "PID 193B = RAM 0xCB28 (same as DPID 03 byte 6)"),
        (7, "cb29", hexb, "PID 1939 = RAM 0xCB29"),
    ],
    0x10: [
        (1, "ubatt_v", lambda d, o: round(d[o] * 0.1, 1), "PID 1916 = 0xCD3A supply voltage, 0.1 V/bit"),
        (2, "rpm", lambda d, o: u16(d, o) / 4, "PID 000C = 0xE15A engine speed *4 (OBD 0C format; 0xFFFF above 16383 rpm)"),
        (4, "rpm_e180", lambda d, o: d[o] * 12.5, "PID 1917 = 0xE180 * 0.08 (rpm/12.5): idle/base target written by idle_target_rpm"),
        (5, "idle_target_rpm", lambda d, o: d[o] * 12.5, "PID 1192 = 0xE16A idle target rpm * 0.08 (rpm/12.5)"),
        (6, "veh_accel_ms2", lambda d, o: round(s8(d, o) * 0.0399, 3),
         "PID 1918 = 0xD180 * 0.544 (s8): vehicle acceleration, about 0.04 m/s^2 per bit"),
        (7, "speed_kmh", u8, "PID 000D = 0xCBC6 vehicle speed km/h (OBD 0D)"),
    ],
    0x11: [
        (1, "cb52", hexb, "PID 1919 = RAM 0xCB52 (written by 0cef58, temperature/sensor block)"),
        (2, "coolant_c", temp, "PID 0005 = 0xCB53 coolant, OBD 05 format (degC = A - 40)"),
        (3, "cb4e", hexb, "PID 191A = RAM 0xCB4E (written by 0ced5a/0cee90)"),
        (4, "iat_c", temp, "PID 000F = 0xCB50 intake air temperature, OBD 0F format"),
        (5, "temp_cb44_c", temp, "PID 191B = 0xCB44 temperature, same conversion as coolant (ambient/second temp?)"),
        (6, "adc_mux2", u8, "PID 1144 = ADC mux input 2 (0xF996 & 0x3FF) >> 2, 0..255 = 0..5 V"),
        (7, "c74d", hexb, "PID 1928 = RAM 0xC74D A/C refrigerant pressure, raw (read by the fan control; written by 0aeff6)"),
    ],
    0x12: [
        (1, "adc_ch12", u8, "PID 191C = ADC ch12 0xF9B2 >> 2 (0..255 = 0..5 V)"),
        (2, "maf_gs", lambda d, o: u16(d, o) / 100, "PID 0010 = 0xD6D0 * 0.868 (OBD 10 format g/s*100; 0 on this MAP engine)"),
        (4, "map_e0dc", u8, "PID 191E = 0xE0DC >> 2 (manifold pressure, about 2 counts per kPa)"),
        (5, "map_kpa", u8, "PID 000B = 0xE0DA * 0x21F >> 16, clamp 255 (OBD 0B format kPa)"),
        (6, None, None, "PID E1FF = 0"),
        (7, None, None, "PID E1FF = 0"),
    ],
    0x13: [
        (1, "pedal1_pct", pct, "PID 12BD = 0xE43E >> 2 pedal sensor 1 (OBD 49 format)"),
        (2, "pedal2_pct", pct, "PID 12BC = 0xE440 >> 2 pedal sensor 2 (OBD 4A format)"),
        (3, "const_191f", u8, "PID 191F = cal 0x703F4 * 0x270 >> 8 (calibration constant)"),
        (4, None, None, "PID E1FF = 0"),
        (5, "pedal_pct", pct, "PID 1920 = 0xCB35 accelerator pedal 0..255 = 0..100 %"),
        (6, None, None, "PID E1FF = 0"),
        (7, None, None, "PID E1FF = 0"),
    ],
    0x14: [
        (1, "throttle1_pct", pct, "PID 12BA = 0xD0C6 >> 2 throttle sensor 1 (OBD 11 format)"),
        (2, "throttle2_pct", pct, "PID 12B9 = 0xD0C8 >> 2 throttle sensor 2 (falls as throttle opens)"),
        (3, "thr_e48e", u8, "PID 1921 = 0xE48E * 0x9C18 >> 16, clamp 255 (learned throttle stop / adaptation 1)"),
        (4, "thr_e490", u8, "PID 1922 = 0xE490 * 0x9C18 >> 16, clamp 255 (learned throttle adaptation 2)"),
        (5, None, None, "PID 0011 = 0xD0C6 >> 2 (same as byte 1)"),
        (6, "d0a1", hexb, "PID 1923 = RAM 0xD0A1 (throttle adaptation status)"),
        (7, "e0ae_q", u8, "PID 193D = 0xE0AE * 0xC80 >> 19, clamp 255"),
    ],
    0x15: [
        (1, None, None, "PID 119B = 0"),
        (2, None, None, "PID 114B = 0"),
        (3, None, None, "PID 1924 = 0"),
        (4, "d070_q", u8, "PID 1170 = 0xD070 >> 7"),
        (5, None, None, "PID E1FF = 0"),
        (6, "d33a_half", u8, "PID 1155 = 0xD33A >> 1 if cal 0x704E1 != 0 else 0"),
        (7, "d341", hexb, "PID 1339 = RAM 0xD341"),
    ],
    0x16: [
        (1, "f6ec_q", u8, "PID 1925 = 0xF6EC * 0xDA7 >> 16, clamp 255 (coil dwell, verified in 0d5062/0dc7a6)"),
        (2, "cc74_q", u8, "PID 1926 = 0xCC74 * 0xDA7 >> 16, clamp 255"),
        (3, "spark_adv_deg", lambda d, o: d[o] / 2 - 64, "PID 000E from ignition angle 0xC906 (OBD 0E format)"),
        (4, "tq_actual", lambda d, o: u16(d, o) - 0x320, "PID 2025 = 0x320 + (0xCFF2 >> 3): actual torque (internal/8, 0x320 offset)"),
        (6, "tq_act_minus_tgt", lambda d, o: u16(d, o) - 0x320,
         "PID 2026 = 0x320 + ((0xCFF2 - 0xE4EA) >> 3): actual minus capped target torque"),
    ],
    0x17: [
        (1, "f95c", u16, "PID 1379 = RAM word 0xF95C (big-endian)"),
        (3, None, None, "PID E1FF = 0"),
        (4, None, None, "PID E1FF = 0"),
        (5, "crk_2024", u8, "PID 2024 = sat(0x3A + 0xD17F) - 0xD17E (crank sensor monitor counters)"),
        (6, "const_2020", lambda d, o: s8(d, o), "PID 2020 = (cal 0x7017B - 0x80) * 3.906, s8"),
        (7, None, None, "PID E1FF = 0"),
    ],
    0x18: [
        (1, "can_ofs_ca5a", u8, "PID 137B = max(0, 0x80 - 0xCA5A) * 0x5F >> 8 (CAN-received signed offset)"),
        (2, "can_ofs_ca5d", u8, "PID 137C = same for 0xCA5D"),
        (3, "can_ofs_ca5b", u8, "PID 137D = same for 0xCA5B"),
        (4, "can_ofs_ca5c", u8, "PID 137E = same for 0xCA5C"),
    ],
    0x19: [
        (1, "stft_pct", lambda d, o: round((d[o] - 128) * 100 / 128, 2), "PID 201E = 0xF464 short-term fuel trim (OBD 06 format)"),
        (2, None, None, "PID E1FF = 0"),
        (3, "adc_ch1", u8, "PID 192C = ADC ch1 0xF9C8 >> 2"),
        (4, "adc_ch3", u8, "PID 192D = ADC ch3 0xF9C4 >> 2"),
    ],
    0x1A: [
        (1, "run_min", u8, "PID 1933 = 0xE6D6 / 60 (time since start, minutes; sys_start_conditions)"),
        (2, "odometer_km", u24, "PID 1901 = 32-bit 0xE6A6:E6A8 >> 3, 24 bits (ECU odometer, km)"),
        (5, "op_minutes", u24, "PID 1902 = 0xD1F6 * 6 (ECU operating time in minutes, 6-min counter)"),
    ],
    0x1B: [
        (1, None, None, "PID 0005 = 0xCB53 coolant (A-40 degC)"),
        (2, "ect2_c", temp, "PID 2001 = 0xCB5C radiator-outlet coolant (A-40 degC)"),
        (3, None, None, "PID E1FF = 0"),
        (4, "thst_target_c", temp, "PID 2003 = 0xC7FA thermostat target coolant (A-40 degC)"),
        (5, "thst_duty_pct", pct, "PID 2004 = 0xD1C0 >> 8 thermostat heater duty (0..100 %)"),
        (6, None, None, "PID E1FF = 0"),
        (7, "thst_state", u8, "PID 2006 = 0xC7FB thermostat control state 0..5"),
    ],
    0x30: [
        (1, "idle_adapt_0", u16, "PID E21E = 0xD384 idle torque adapt (A/C off default)"),
        (3, "idle_adapt_2", u16, "PID E21F = 0xD388 idle torque adapt (A/C off FDC4.6)"),
        (5, "idle_adapt_ac_f", u16, "PID E220 = 0xD38A filtered A/C-on idle adapt"),
    ],
    0x31: [
        (1, "lam_ltft_add_raw", lambda d, o: u16(d, o) - 0x10000 if d[o] & 0x80 else u16(d, o),
         "PID E221 = 0xF47A idle additive LTFT (s16, 5.333 us/tick)"),
        (3, "lam_ltft_mul_pct", lambda d, o: round((u16(d, o) - 0x10000 if d[o] & 0x80 else u16(d, o)) * 100 / 65536, 2),
         "PID E222 = 0xF470 blended multiplicative LTFT (%)"),
        (5, "lam_stft_pct", lambda d, o: round((u16(d, o) - 0x10000 if d[o] & 0x80 else u16(d, o)) * 100 / 65536, 2),
         "PID E223 = 0xF464 short-term fuel trim (%)"),
        (7, "lam_fa_ratio", u8, "PID E124 = 0xCC0D fuel/air ratio byte"),
    ],
    0x32: [
        (1, "thr_adapt_flags", u16, "PID F116/F117 = 0xE49E throttle adaptation status/abort flags"),
        (3, "thr_angle_q", u8, "PID E126 = 0xD0BC >> 6 actual throttle angle"),
        (4, "coil_fb_c1", u8, "PID E12C = 0xD362 >> 3 filtered coil feedback"),
        (5, "coil_fb_c3", u8, "PID E12D = 0xD368 >> 3 filtered coil feedback"),
        (6, "coil_fb_c4", u8, "PID E12E = 0xD364 >> 3 filtered coil feedback"),
        (7, "coil_fb_c2", u8, "PID E12F = 0xD366 >> 3 filtered coil feedback"),
    ],
    0x33: [
        (1, "crk_err_weight", u8, "PID E229 = 0xC7BB P0335 crank tooth error weight"),
        (2, "crk_sync_err", u16, "PID E22A = 0xF750 last sync-loss reason / counts"),
        (4, "crk_f72e", u16, "PID E22B = 0xF72E crk_isr_caprel word"),
    ],
    0x35: [
        (1, "misf_emiss_peak_dc", u16, "PID 2266 = 0xE10C 1000-rev misfire peak scaled"),
        (3, "misf_cat_peak_dc", u16, "PID 2267 = 0xE10A 200-rev misfire peak scaled"),
    ],
    0x36: [
        (1, "cam_in_stop_a", u8, "PID 7200 = 0xD4EC intake cam end-stop adapt byte"),
        (2, "cam_in_stop_b", u8, "PID 7201 = 0xD4ED intake cam end-stop adapt byte"),
        (3, "cam_ex_stop_a", u8, "PID 7202 = 0xD620 exhaust cam end-stop adapt byte"),
        (4, "cam_ex_stop_b", u8, "PID 7203 = 0xD621 exhaust cam end-stop adapt byte"),
        (5, "cam_in_learn_state", u8, "PID 7208 = 0xD4DC intake cam learn state 0..5"),
        (6, "cam_ex_learn_state", u8, "PID 7209 = 0xD610 exhaust cam learn state 0..5"),
    ],
    0x37: [
        (1, "cam_in_filt_raw", u8, "PID 7206 = 0xD41E intake cam filtered position (0.375 degCA/LSB)"),
        (2, "cam_ex_filt_raw", u8, "PID 7207 = 0xD552 exhaust cam filtered position (0.375 degCA/LSB)"),
        (3, "cam_in_diag_w", u16, "PID 7204 = 0xD416 intake cam diag word"),
        (5, "cam_ex_diag_w", u16, "PID 7205 = 0xD54A exhaust cam diag word"),
        (7, "cam_ctrl_state", u8, "PID 7303 = 0xD3EA cam control release state"),
    ],
    0x38: [
        (1, "fd52_13", u8, "PID F120 = bit 0 is 0xFD52.13"),
    ],
}

# OBD mode 01 PIDs as this ECU computes them (PID switch 0x0CC570, live data)
OBD = {
    0x03: ("obd_fuel_status", lambda d: f"{d[0]:02X}{d[1]:02X}" if len(d) > 1 else f"{d[0]:02X}", "fuel system status"),
    0x04: ("obd_load_pct", lambda d: round(d[0] * 100 / 255, 2), "load = 0xD6D2 * 256 / cal 0x70200"),
    0x05: ("obd_coolant_c", lambda d: d[0] - 40, "coolant (0xCB53)"),
    0x06: ("obd_stft_pct", lambda d: round((d[0] - 128) * 100 / 128, 2), "short-term fuel trim (0xF464)"),
    0x07: ("obd_ltft_pct", lambda d: round((d[0] - 128) * 100 / 128, 2), "long-term fuel trim (0xF470)"),
    0x0B: ("obd_map_kpa", lambda d: d[0], "MAP (0xE0DA)"),
    0x0C: ("obd_rpm", lambda d: (d[0] << 8 | d[1]) / 4, "rpm (0xE15A)"),
    0x0D: ("obd_speed_kmh", lambda d: d[0], "speed (0xCBC6)"),
    0x0E: ("obd_spark_adv_deg", lambda d: d[0] / 2 - 64, "timing advance (0xC906)"),
    0x0F: ("obd_iat_c", lambda d: d[0] - 40, "IAT (0xCB50)"),
    0x10: ("obd_maf_gs", lambda d: (d[0] << 8 | d[1]) / 100, "MAF (0xD6D0)"),
    0x11: ("obd_throttle_pct", lambda d: round(d[0] * 100 / 255, 2), "throttle sensor 1 (0xD0C6 >> 2)"),
    0x45: ("obd_rel_throttle_pct", lambda d: round(d[0] * 100 / 255, 2), "(0xD0C6 - 0xE494) >> 2"),
    0x49: ("obd_pedal_d_pct", lambda d: round(d[0] * 100 / 255, 2), "pedal sensor 1 (0xE43E >> 2)"),
    0x4A: ("obd_pedal_e_pct", lambda d: round(d[0] * 100 / 255, 2), "pedal sensor 2 (0xE440 >> 2)"),
    0x4C: ("obd_cmd_throttle_pct", lambda d: round(d[0] * 100 / 255, 2), "commanded throttle 255 * 0xD0BE / cal 0x707F8"),
}

LINE = re.compile(r"^\((\d+\.\d+)\)\s+\S+\s+([0-9A-Fa-f]+)#([0-9A-Fa-f]*)(\s+TX)?")


def columns():
    cols = []
    for dpid in sorted(DPIDS):
        for off, name, fn, desc in DPIDS[dpid]:
            if name:
                cols.append((name, f"DPID {dpid:02X} byte {off}: {desc}"))
    for pid in sorted(OBD):
        cols.append((OBD[pid][0], f"OBD 01 {pid:02X}: {OBD[pid][2]}"))
    return cols


def frames(path):
    with open(path) as f:
        for ln in f:
            m = LINE.match(ln)
            if m:
                yield float(m.group(1)), int(m.group(2), 16), bytes.fromhex(m.group(3)), bool(m.group(4))


def decode(path):
    """Yield (time, {name: value}) per decoded frame / message."""
    rx = None  # ISO-TP reassembly on 0x7E8: [expected_len, bytes]
    for t, cid, d, tx in frames(path):
        if tx:
            continue
        if cid == DPID_ID and d and d[0] in DPIDS:
            if len(d) < 8:
                continue
            vals = {}
            for off, name, fn, _ in DPIDS[d[0]]:
                if name:
                    vals[name] = fn(d, off)
            yield t, vals
        elif cid == ECU_RX and d:
            pci = d[0] >> 4
            if pci == 0:
                msg = d[1:1 + (d[0] & 0xF)]
            elif pci == 1:
                rx = [((d[0] & 0xF) << 8) | d[1], bytearray(d[2:])]
                continue
            elif pci == 2 and rx:
                rx[1] += d[1:]
                if len(rx[1]) < rx[0]:
                    continue
                msg, rx = bytes(rx[1][:rx[0]]), None
            else:
                continue
            if len(msg) >= 3 and msg[0] == 0x41 and msg[1] in OBD:
                name, fn, _ = OBD[msg[1]]
                yield t, {name: fn(msg[2:])}
            elif len(msg) >= 5 and msg[0] == 0x63:
                addr = msg[1] << 16 | msg[2] << 8 | msg[3]
                data = msg[4:]
                if len(data) == 1:
                    yield t, {f"mem_{addr:05X}": data[0]}
                else:
                    yield t, {f"mem_{addr + i:05X}": data[i] << 8 | data[i + 1] for i in range(0, len(data) - 1, 2)}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("log", nargs="?")
    ap.add_argument("--from", dest="t0", type=float, help="start: epoch seconds, or seconds after the first frame if < 1e9")
    ap.add_argument("--to", dest="t1", type=float, help="end: epoch seconds, or seconds after the first frame if < 1e9")
    ap.add_argument("--cols", help="comma list of substrings; keep only columns whose name contains one")
    ap.add_argument("--resample", type=float, help="emit one row every N seconds with held values")
    ap.add_argument("--abs", action="store_true", help="print absolute epoch time instead of seconds from start")
    ap.add_argument("--list", action="store_true", help="list columns and their sources, then exit")
    a = ap.parse_args(argv)

    if a.list:
        for name, desc in columns():
            print(f"{name:22s} {desc}")
        return
    if not a.log:
        ap.error("log file required")

    events = list(decode(a.log))
    if not events:
        sys.exit("no DPID/OBD frames found")
    start = next(f[0] for f in frames(a.log))
    t0 = None if a.t0 is None else (a.t0 if a.t0 > 1e9 else start + a.t0)
    t1 = None if a.t1 is None else (a.t1 if a.t1 > 1e9 else start + a.t1)

    names = [n for n, _ in columns()]
    seen = set(n for _, v in events for n in v)
    cols = [n for n in names if n in seen] + sorted(n for n in seen if n not in names)
    if a.cols:
        keys = [k.strip() for k in a.cols.split(",") if k.strip()]
        cols = [c for c in cols if any(k in c for k in keys)]

    w = csv.writer(sys.stdout)
    w.writerow(["time"] + cols)
    cur = {}

    def row(t):
        tt = f"{t:.3f}" if a.abs else f"{t - start:.3f}"
        w.writerow([tt] + [cur.get(c, "") for c in cols])

    if a.resample:
        nxt = None
        for t, vals in events:
            if t1 is not None and t > t1:
                break
            if nxt is None:
                nxt = t0 if t0 is not None else t
            while t >= nxt:
                if t0 is None or nxt >= t0:
                    row(nxt)
                nxt += a.resample
            cur.update(vals)
    else:
        for t, vals in events:
            cur.update(vals)
            if t0 is not None and t < t0:
                continue
            if t1 is not None and t > t1:
                break
            if a.cols and not any(c in vals for c in cols):
                continue
            row(t)


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        pass
