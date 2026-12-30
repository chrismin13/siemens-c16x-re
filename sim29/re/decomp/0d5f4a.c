// thr_limphome_angle_calc @ 0d5f4a  (300 bytes)

/* Helper (0d5128/0d5164/0d5212): scales limp-home rest span (0xE4C8-0xE780, 0xE782-0xE4CA) by
   0xF2060>>9 (clamp 0xF2058, fallback 0xF204C) -> NVM 0xE78C; updated in 7M51BGA */

short thr_limphome_angle_calc(void)

{
  short sVar1;
  uint uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  
  uVar8 = DAT_00e4c8;
  uVar3 = v_thr_nvm_stop1_lo;
  uVar6 = lib_sub_sat_u16(uVar8,uVar3);
  uVar2 = (uint)c_thr_adc_to_ang_scale * (uint)uVar6 >> 9;
  sVar7 = (short)(uVar2 >> 0x10);
  uVar6 = (ushort)uVar2;
  if (sVar7 == 0 && (sVar7 != 0 || uVar6 <= c_thr_lh_ang_max)) {
    DAT_00f6ee = uVar6;
  }
  else {
    DAT_00f6ee = c_thr_lh_ang_max;
  }
  uVar3 = v_thr_nvm_stop2_lo;
  uVar8 = DAT_00e4ca;
  uVar6 = lib_sub_sat_u16(uVar3,uVar8);
  uVar2 = (uint)c_thr_adc_to_ang_scale * (uint)uVar6 >> 9;
  sVar1 = (short)(uVar2 >> 0x10);
  uVar6 = (ushort)uVar2;
  sVar7 = -(ushort)(c_thr_lh_ang_max < uVar6) - sVar1;
  if (sVar1 != 0 || sVar1 == 0 && c_thr_lh_ang_max < uVar6) {
    DAT_00f6f0 = c_thr_lh_ang_max;
  }
  else {
    DAT_00f6f0 = uVar6;
  }
  uVar6 = DAT_00fd7a;
  if ((uVar6 & 0x800) == 0) {
    uVar6 = v_mon_flags_fd52;
    if (((uVar6 & 8) == 0) &&
       (((uVar6 = DAT_00fd7c, (uVar6 & 0x800) == 0 || (uVar6 = DAT_00fd7c, (uVar6 & 0x1000) == 0))
        && (uVar6 = DAT_00fd7e, (uVar6 & 1) == 0)))) {
      uVar6 = DAT_00fd7a;
      if ((uVar6 & 1) == 0) {
        uVar6 = DAT_00fd7a;
        if ((uVar6 & 4) == 0) {
          uVar6 = DAT_00fd7a;
          if ((uVar6 & 8) == 0) {
            uVar6 = DAT_00fd7a;
            if ((uVar6 & 2) == 0) {
              uVar6 = DAT_00fd7c;
              if ((uVar6 & 0x100) == 0) {
                uVar8 = DAT_00f6ee;
                sVar7 = sys_ram_csum_write_u16(0xe78c,uVar8);
              }
              else {
                uVar8 = DAT_00f6ee;
                sVar7 = sys_ram_csum_write_u16(0xe78c,uVar8);
              }
            }
            else {
              uVar6 = DAT_00f6ee;
              uVar4 = DAT_00f6f0;
              uVar5 = DAT_00f6f0;
              if (uVar6 == uVar5 || uVar6 < uVar4) {
                uVar8 = DAT_00f6f0;
              }
              else {
                uVar8 = DAT_00f6ee;
              }
              sVar7 = sys_ram_csum_write_u16(0xe78c,uVar8);
            }
          }
          else {
            uVar8 = DAT_00f6f0;
            sVar7 = sys_ram_csum_write_u16(0xe78c,uVar8);
          }
        }
        else {
          uVar8 = DAT_00f6ee;
          sVar7 = sys_ram_csum_write_u16(0xe78c,uVar8);
        }
      }
    }
    else {
      sVar7 = sys_ram_csum_write_u16(0xe78c,c_thr_lh_ang_fallback);
    }
  }
  else {
    uVar8 = DAT_00f6ee;
    sVar7 = sys_ram_csum_write_u16(0xe78c,uVar8);
  }
  return sVar7;
}


/* ---- disassembly ----
0d5f4a  mov [-r0],r9
0d5f4c  mov [-r0],r8
0d5f4e  mov [-r0],r7
0d5f50  mov r12,0xe4c8
0d5f54  mov r13,0xe780
0d5f58  calls 0x09909e
0d5f5c  mov r7,r4
0d5f5e  mov r8,0x2060
0d5f62  mulu r8,r7
0d5f64  mov r9,0xfe0c
0d5f68  mov r8,0xfe0e
0d5f6c  mov r4,r9
0d5f6e  shr r8,#0x9
0d5f70  shr r9,#0x9
0d5f72  shl r4,#0x7
0d5f74  or r8,r4
0d5f76  mov r4,0x2058
0d5f7a  mov r5,#0x0
0d5f7c  sub r4,r8
0d5f7e  subc r5,r9
0d5f80  jmpr cc_NC,0x0d5f8c
0d5f82  mov r4,0x2058
0d5f86  mov 0xf6ee,r4
0d5f8a  jmpr cc_UC,0x0d5f92
0d5f8c  LAB_0d5f8c: mov r4,r8
0d5f8e  mov 0xf6ee,r4
0d5f92  LAB_0d5f92: mov r12,0xe782
0d5f96  mov r13,0xe4ca
0d5f9a  calls 0x09909e
0d5f9e  mov r7,r4
0d5fa0  mov r8,0x2060
0d5fa4  mulu r8,r7
0d5fa6  mov r9,0xfe0c
0d5faa  mov r8,0xfe0e
0d5fae  mov r4,r9
0d5fb0  shr r8,#0x9
0d5fb2  shr r9,#0x9
0d5fb4  shl r4,#0x7
0d5fb6  or r8,r4
0d5fb8  mov r4,0x2058
0d5fbc  mov r5,#0x0
0d5fbe  sub r4,r8
0d5fc0  subc r5,r9
0d5fc2  jmpr cc_NC,0x0d5fce
0d5fc4  mov r4,0x2058
0d5fc8  mov 0xf6f0,r4
0d5fcc  jmpr cc_UC,0x0d5fd4
0d5fce  LAB_0d5fce: mov r4,r8
0d5fd0  mov 0xf6f0,r4
0d5fd4  LAB_0d5fd4: jb 0xfd7a.0xb,0x0d6062
0d5fd8  jb 0xfd52.0x3,0x0d5fe8
0d5fdc  jnb 0xfd7c.0xb,0x0d5fe4
0d5fe0  jb 0xfd7c.0xc,0x0d5fe8
0d5fe4  LAB_0d5fe4: jnb 0xfd7e.0x0,0x0d5ff6
0d5fe8  LAB_0d5fe8: mov r12,#0xe78c
0d5fec  mov r13,0x204c
0d5ff0  calls 0x09aa3e
0d5ff4  jmpr cc_UC,0x0d606e
0d5ff6  LAB_0d5ff6: jb 0xfd7a.0x0,0x0d606e
0d5ffa  jnb 0xfd7a.0x2,0x0d600c
0d5ffe  mov r12,#0xe78c
0d6002  mov r13,0xf6ee
0d6006  calls 0x09aa3e
0d600a  jmpr cc_UC,0x0d606e
0d600c  LAB_0d600c: jnb 0xfd7a.0x3,0x0d601e
0d6010  mov r12,#0xe78c
0d6014  mov r13,0xf6f0
0d6018  calls 0x09aa3e
0d601c  jmpr cc_UC,0x0d606e
0d601e  LAB_0d601e: jnb 0xfd7a.0x1,0x0d6042
0d6022  mov r12,#0xe78c
0d6026  mov r4,0xf6ee
0d602a  cmp r4,0xf6f0
0d602e  jmpr cc_ULE,0x0d6038
0d6030  jmpr cc_UC,0x0d6032
0d6032  LAB_0d6032: mov r13,0xf6ee
0d6036  jmpr cc_UC,0x0d603c
0d6038  LAB_0d6038: mov r13,0xf6f0
0d603c  LAB_0d603c: calls 0x09aa3e
0d6040  jmpr cc_UC,0x0d606e
0d6042  LAB_0d6042: jnb 0xfd7c.0x8,0x0d6054
0d6046  mov r12,#0xe78c
0d604a  mov r13,0xf6ee
0d604e  calls 0x09aa3e
0d6052  jmpr cc_UC,0x0d606e
0d6054  LAB_0d6054: mov r12,#0xe78c
0d6058  mov r13,0xf6ee
0d605c  calls 0x09aa3e
0d6060  jmpr cc_UC,0x0d606e
0d6062  LAB_0d6062: mov r12,#0xe78c
0d6066  mov r13,0xf6ee
0d606a  calls 0x09aa3e
0d606e  LAB_0d606e: mov r7,[r0+]
0d6070  mov r8,[r0+]
0d6072  mov r9,[r0+]
0d6074  rets
*/
