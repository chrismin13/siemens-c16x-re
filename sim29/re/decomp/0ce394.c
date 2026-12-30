// lam_trim_diag_kl15_init @ 0ce394  (38 bytes)

/* KL15 init (0ddb62): resets fuel-trim diag counters 0xD1DE/E0=0, timers 0xD1E2/E4=0xF1EF2, clears
   DTC 0x72 via 0b15ae -> 0xFD5C.9 */

void lam_trim_diag_kl15_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00d1de = 0;
  DAT_00d1e0 = 0;
  DAT_00d1e2 = DAT_0f1ef2;
  DAT_00d1e4 = DAT_0f1ef2;
  obd_fault_pass_reset(0x72);
  uVar1 = v_mon_flags_fd5c;
  uVar3 = PSW;
  uVar2 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar2 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  return;
}


/* ---- disassembly ----
0ce394  mov 0xd1de,0xff1c
0ce398  mov 0xd1e0,0xff1c
0ce39c  mov r4,0x1ef2
0ce3a0  mov 0xd1e2,r4
0ce3a4  mov r5,0x1ef2
0ce3a8  mov 0xd1e4,r5
0ce3ac  mov r12,#0x72
0ce3b0  calls 0x0b15ae
0ce3b4  bmov 0xfd5c.0x9,0xff10.0x6
0ce3b8  rets
*/
