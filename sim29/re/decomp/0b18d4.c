// obd_simcond_env_update @ 0b18d4  (190 bytes)

/* Update min/max RPM (0xD198) and load (0xC3D7) envelope in 12-byte similar-conditions bucket
   0xF698[R12] per condition bits R13 */

void obd_simcond_env_update(short param_1,ushort param_2)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  
  if ((param_2 & 1) != 0) {
    if ((param_2 & 2) == 0) {
      if ((param_2 & 4) != 0) {
        param_1 = param_1 * 0xc;
        uVar1 = v_rpm_u16;
        if (*(ushort *)((uint3)(param_1 - 0x964U & 0x3fff) + 0xf0000) < uVar1) {
          uVar6 = v_rpm_u16;
          *(undefined2 *)((uint3)(param_1 - 0x964U & 0x3fff) + 0xf0000) = uVar6;
        }
        uVar1 = *(ushort *)((uint3)(param_1 - 0x966U & 0x3fff) + 0xf0000);
        uVar7 = v_rpm_u16;
        uVar8 = v_rpm_u16;
        if (uVar1 != uVar8 && uVar7 <= uVar1) {
          uVar6 = v_rpm_u16;
          *(undefined2 *)((uint3)(param_1 - 0x966U & 0x3fff) + 0xf0000) = uVar6;
        }
        bVar2 = v_obd_calc_load_prev;
        if (*(byte *)((uint3)(param_1 - 0x967U & 0x3fff) + 0xf0000) < bVar2) {
          uVar3 = v_obd_calc_load_prev;
          *(undefined1 *)((uint3)(param_1 - 0x967U & 0x3fff) + 0xf0000) = uVar3;
        }
        bVar2 = *(byte *)((uint3)(param_1 - 0x968U & 0x3fff) + 0xf0000);
        bVar4 = v_obd_calc_load_prev;
        bVar5 = v_obd_calc_load_prev;
        if (bVar2 != bVar5 && bVar4 <= bVar2) {
          uVar3 = v_obd_calc_load_prev;
          *(undefined1 *)((uint3)(param_1 - 0x968U & 0x3fff) + 0xf0000) = uVar3;
        }
      }
    }
    else {
      param_1 = param_1 * 0xc;
      uVar1 = v_rpm_u16;
      if (*(ushort *)((uint3)(param_1 - 0x95eU & 0x3fff) + 0xf0000) < uVar1) {
        uVar6 = v_rpm_u16;
        *(undefined2 *)((uint3)(param_1 - 0x95eU & 0x3fff) + 0xf0000) = uVar6;
      }
      uVar1 = *(ushort *)((uint3)(param_1 - 0x960U & 0x3fff) + 0xf0000);
      uVar7 = v_rpm_u16;
      uVar8 = v_rpm_u16;
      if (uVar1 != uVar8 && uVar7 <= uVar1) {
        uVar6 = v_rpm_u16;
        *(undefined2 *)((uint3)(param_1 - 0x960U & 0x3fff) + 0xf0000) = uVar6;
      }
      uVar1 = (short)&m_mon_ign_opt_data + param_1;
      bVar2 = v_obd_calc_load_prev;
      if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < bVar2) {
        uVar3 = v_obd_calc_load_prev;
        *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar3;
      }
      bVar2 = *(byte *)((uint3)(param_1 - 0x962U & 0x3fff) + 0xf0000);
      bVar4 = v_obd_calc_load_prev;
      bVar5 = v_obd_calc_load_prev;
      if (bVar2 != bVar5 && bVar4 <= bVar2) {
        uVar3 = v_obd_calc_load_prev;
        *(undefined1 *)((uint3)(param_1 - 0x962U & 0x3fff) + 0xf0000) = uVar3;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b18d4  mov [-r0],r6
0b18d6  mov r4,#0x1
0b18d8  and r4,r13
0b18da  cmp r4,#0x0
0b18dc  jmpr cc_EQ,0x0b198e
0b18de  mov r4,#0x2
0b18e0  and r4,r13
0b18e2  cmp r4,#0x0
0b18e4  jmpr cc_EQ,0x0b1936
0b18e6  mov r14,#0xf698
0b18ea  mov r4,r12
0b18ec  shl r4,#0x2
0b18ee  sub r4,r12
0b18f0  shl r4,#0x2
0b18f2  add r14,r4
0b18f4  mov r15,r14
0b18f6  add r15,#0xa
0b18fa  mov r4,[r15]
0b18fc  cmp r4,0xd198
0b1900  jmpr cc_NC,0x0b1906
0b1902  mov [r15],0xd198
0b1906  LAB_0b1906: mov r15,r14
0b1908  add r15,#0x8
0b190c  mov r4,[r15]
0b190e  cmp r4,0xd198
0b1912  jmpr cc_ULE,0x0b1918
0b1914  mov [r15],0xd198
0b1918  LAB_0b1918: mov r15,r14
0b191a  add r15,#0x7
0b191c  movb RL4,[r15]
0b191e  cmpb RL4,0xc3d7
0b1922  jmpr cc_NC,0x0b1928
0b1924  movb [r15],0xc3d7
0b1928  LAB_0b1928: mov r15,r14
0b192a  add r15,#0x6
0b192c  movb RL4,[r15]
0b192e  cmpb RL4,0xc3d7
0b1932  jmpr cc_ULE,0x0b198e
0b1934  jmpr cc_UC,0x0b198a
0b1936  LAB_0b1936: mov r4,#0x4
0b1938  and r4,r13
0b193a  cmp r4,#0x0
0b193c  jmpr cc_EQ,0x0b198e
0b193e  mov r14,#0xf698
0b1942  mov r4,r12
0b1944  shl r4,#0x2
0b1946  sub r4,r12
0b1948  shl r4,#0x2
0b194a  add r14,r4
0b194c  mov r6,r14
0b194e  add r6,#0x4
0b1950  mov r4,[r6]
0b1952  cmp r4,0xd198
0b1956  jmpr cc_NC,0x0b195c
0b1958  mov [r6],0xd198
0b195c  LAB_0b195c: mov r6,r14
0b195e  add r6,#0x2
0b1960  mov r4,[r6]
0b1962  cmp r4,0xd198
0b1966  jmpr cc_ULE,0x0b196c
0b1968  mov [r6],0xd198
0b196c  LAB_0b196c: mov r6,r14
0b196e  add r6,#0x1
0b1970  movb RL4,[r6]
0b1972  cmpb RL4,0xc3d7
0b1976  jmpr cc_NC,0x0b197c
0b1978  movb [r6],0xc3d7
0b197c  LAB_0b197c: movb RL4,[r14]
0b197e  cmpb RL4,0xc3d7
0b1982  jmpr cc_ULE,0x0b198e
0b1984  movb [r14],0xc3d7
0b1988  jmpr cc_UC,0x0b198e
0b198a  LAB_0b198a: movb [r15],0xc3d7
0b198e  LAB_0b198e: mov r6,[r0+]
0b1990  rets
*/
