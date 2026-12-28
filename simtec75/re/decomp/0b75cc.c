// obd_dtc_clear @ 0b75cc  (264 bytes)

/* clear one fault id (delete entry, clear its bit in 0xFD9E bitmap, callback, 0xC81D |= 0x24) or
   0xFF = all (also 0xD1F4 = 0xD1F6, 0x0C8DA2, monitor re-init 0x0A63FE, 0x0CE2D6, 0x0D0EC4)
   (verified) */

void obd_dtc_clear(byte param_1)

{
  byte bVar1;
  ushort uVar2;
  
  if (param_1 == 0xff) {
    uVar2 = 0;
    if (v_flt_count != 0) {
      do {
        if (*(byte *)((uint3)(uVar2 * 0x20 + 0xd1fa & 0x3fff) + 0x70000) < 0x77) {
          sys_call_far_r4r5();
        }
        uVar2 = uVar2 + 1;
      } while (uVar2 < v_flt_count);
    }
    uVar2 = 0;
    do {
      *(undefined2 *)(&v_flt_tab + (uVar2 << 1)) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0xa0);
    v_flt_count = 0;
    v_flt_active_count = 0;
    uVar2 = 0;
    do {
      *(undefined2 *)((int3)&v_flt_present_bits + (uint3)(uVar2 << 1)) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 < 8);
    uVar2 = 1;
    do {
      *(byte *)((uint3)(uVar2 + 0xc81d & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(uVar2 + 0xc81d & 0x3fff) + 0x70000) | 0x24;
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x77);
    DAT_00d1f4 = DAT_00d1f6;
    obd_readiness_clear_all();
    v_cru_flags = v_cru_flags & 0xff7f;
    mon_init();
    sys_egas_reset_latch_clr();
    tq_mon_prelimit_cnt_clear();
  }
  else {
    bVar1 = obd_fault_find_slot(param_1);
    if (v_flt_count <= bVar1) {
      return;
    }
    obd_fault_delete_slot(bVar1);
    uVar2 = (ushort)(param_1 >> 4) * 2 - 0x262;
    *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000) & ~(1 << (param_1 & 0xf));
    sys_call_far_r4r5();
    *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) | 0x24;
  }
  v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
  return;
}


/* ---- disassembly ----
0b75cc  mov [-r0],r7
0b75ce  mov [-r0],r6
0b75d0  mov r7,r12
0b75d2  cmpb RL7,#0xff
0b75d6  jmpa cc_NE,0x0b767a
0b75da  mov r12,#0x0
0b75dc  movbz r7,0xc81a
0b75e0  cmp r7,#0x0
0b75e2  jmpr cc_ULE,0x0b7616
0b75e4  LAB_0b75e4: mov r13,#0xd1fa
0b75e8  mov r6,r12
0b75ea  shl r6,#0x5
0b75ec  add r13,r6
0b75ee  movb RL6,[r13]
0b75f0  cmpb RL6,#0x77
0b75f4  jmpr cc_NC,0x0b760c
0b75f6  mov r6,r12
0b75f8  movb RL7,[r13]
0b75fa  movbz r7,RL7
0b75fc  shl r7,#0x3
0b75fe  mov r4,[r7+#0x8e92]
0b7602  mov r5,[r7+#0x8e94]
0b7606  calls 0x0bfff8
0b760a  mov r12,r6
0b760c  LAB_0b760c: add r12,#0x1
0b760e  movbz r6,0xc81a
0b7612  cmp r12,r6
0b7614  jmpr cc_C,0x0b75e4
0b7616  LAB_0b7616: mov r12,#0x0
0b7618  LAB_0b7618: mov r6,0xff1c
0b761c  mov r7,r12
0b761e  shl r7,#0x1
0b7620  mov [r7+#0xd1fa],r6
0b7624  add r12,#0x1
0b7626  cmp r12,#0xa0
0b762a  jmpr cc_C,0x0b7618
0b762c  movb 0xc81a,0xff1c
0b7630  movb 0xc81c,0xff1c
0b7634  mov r12,#0x0
0b7636  LAB_0b7636: mov r6,#0x0
0b7638  mov r7,r12
0b763a  shl r7,#0x1
0b763c  mov [r7+#0xfd9e],r6
0b7640  add r12,#0x1
0b7642  cmp r12,#0x7
0b7644  jmpr cc_ULE,0x0b7636
0b7646  mov r12,#0x1
0b7648  LAB_0b7648: mov r6,#0xc81d
0b764c  add r6,r12
0b764e  movb RL7,[r6]
0b7650  orb RL7,#0x24
0b7654  movb [r6],RL7
0b7656  add r12,#0x1
0b7658  cmp r12,#0x77
0b765c  jmpr cc_C,0x0b7648
0b765e  mov r6,0xd1f6
0b7662  mov 0xd1f4,r6
0b7666  calls 0x0c8da2
0b766a  bclr 0xfd3c.0x7
0b766c  calls 0x0a63fe
0b7670  calls 0x0ce2d6
0b7674  calls 0x0d0ec4
0b7678  jmpr cc_UC,0x0b76cc
0b767a  LAB_0b767a: movbz r12,RL7
0b767c  calls 0x0b7412
0b7680  movb RL6,RL4
0b7682  cmpb RL6,0xc81a
0b7686  jmpr cc_NC,0x0b76ce
0b7688  movbz r12,RL6
0b768a  calls 0x0b7964
0b768e  mov r12,#0xfd9e
0b7692  movbz r6,RL7
0b7694  shr r6,#0x4
0b7696  shl r6,#0x1
0b7698  add r12,r6
0b769a  mov r6,[r12]
0b769c  movbz r1,RL7
0b769e  and r1,#0xf
0b76a2  mov r13,#0x1
0b76a4  shl r13,r1
0b76a6  cpl r13
0b76a8  and r6,r13
0b76aa  mov [r12],r6
0b76ac  movbz r6,RL7
0b76ae  shl r6,#0x3
0b76b0  mov r4,[r6+#0x8e92]
0b76b4  mov r5,[r6+#0x8e94]
0b76b8  calls 0x0bfff8
0b76bc  mov r6,#0xc81d
0b76c0  movbz r7,RL7
0b76c2  add r6,r7
0b76c4  movb RL7,[r6]
0b76c6  orb RL7,#0x24
0b76ca  movb [r6],RL7
0b76cc  LAB_0b76cc: bset 0xfd44.0x7
0b76ce  LAB_0b76ce: mov r6,[r0+]
0b76d0  mov r7,[r0+]
0b76d2  rets
*/
