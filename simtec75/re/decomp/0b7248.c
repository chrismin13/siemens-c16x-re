// obd_fault_report_rom @ 0b7248  (284 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* special immediate report for id 0x48 (P0601 ROM checksum) from 0xE750 */

void obd_fault_report_rom(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  
  bVar4 = obd_fault_find_slot(0x48);
  if ((bVar4 < v_flt_count) ||
     (((*(byte *)((uint3)(DAT_0910d0 + 0x10U & 0x3fff) + 0x70000) & 1) != 0 &&
      (_v_rom_fault_src != 0)))) {
    if ((v_flt_count <= bVar4) && (bVar4 = obd_fault_alloc_slot(0x48,1), v_flt_count <= bVar4)) {
      if (_v_rom_fault_src == 0) {
        return;
      }
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
      v_flt_status_tmp = v_flt_status_tmp | 2;
      return;
    }
    sVar3 = (ushort)bVar4 * 0x20;
    bVar4 = *(byte *)((uint3)(sVar3 + 0xd1feU & 0x3fff) + 0x70000);
    v_flt_status_tmp = (ushort)bVar4;
    if ((_v_rom_fault_src == 0) ||
       (uVar1 = DAT_0910d0 + 0x10, (*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 1) == 0)) {
      DAT_00c865 = DAT_00c865 & 0xdb;
      if ((bVar4 & 2) == 0) goto LAB_0b735c;
      v_flt_status_tmp = v_flt_status_tmp & 0xff7d;
      *(undefined1 *)((uint3)(sVar3 + 0xd200U & 0x3fff) + 0x70000) = 0;
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
    }
    else {
      if ((bVar4 & 2) == 0) {
        *(undefined1 *)((uint3)(sVar3 + 0xd200U & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(DAT_0910d0 + 3U & 0x3fff) + 0x70000);
        v_flt_status_tmp = 0x5a;
        v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
        *(undefined1 *)((uint3)(sVar3 + 0xd203U & 0x3fff) + 0x70000) = c_flt_aging_cycles;
        uVar2 = sVar3 + 0xd202;
        if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) != -1) {
          *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
               *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) + '\x01';
        }
      }
      if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 2) != 0) {
        v_flt_status_tmp = v_flt_status_tmp | 0x80;
      }
      *(undefined1 *)((uint3)(sVar3 + 0xd1fcU & 0x3fff) + 0x70000) = 1;
      *(undefined1 *)((uint3)(sVar3 + 0xd1fdU & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(DAT_0910d0 + 8U & 0x3fff) + 0x70000);
      DAT_00c865 = DAT_00c865 | 0x24;
    }
    *(byte *)((uint3)(sVar3 + 0xd1feU & 0x3fff) + 0x70000) =
         (byte)v_flt_status_tmp & 0xda | DAT_00c865 & 0x25;
  }
  else {
    v_flt_status_tmp = 0;
    DAT_00c865 = DAT_00c865 & 0xdb;
  }
LAB_0b735c:
  obd_fault_count_active();
  return;
}


/* ---- disassembly ----
0b7248  mov [-r0],r6
0b724a  mov r12,#0x48
0b724e  calls 0x0b7412
0b7252  movb RL6,RL4
0b7254  cmpb RL6,0xc81a
0b7258  jmpr cc_C,0x0b7272
0b725a  mov r12,0x90d0
0b725e  movb RL1,[r12+#0x10]
0b7262  jb r1.0x0,0x0b726a
0b7266  jmpa cc_UC,0x0b7350
0b726a  LAB_0b726a: mov r13,0xe750
0b726e  jmpa cc_EQ,0x0b7350
0b7272  LAB_0b7272: cmpb RL6,0xc81a
0b7276  jmpr cc_C,0x0b729a
0b7278  mov r12,#0x48
0b727c  mov r13,#0x1
0b727e  calls 0x0b7850
0b7282  movb RL6,RL4
0b7284  cmpb RL6,0xc81a
0b7288  jmpr cc_C,0x0b729a
0b728a  mov r6,0xe750
0b728e  jmpa cc_EQ,0x0b7360
0b7292  bset 0xfd9c.0x1
0b7294  bset 0xfd44.0x7
0b7296  jmpa cc_UC,0x0b7360
0b729a  LAB_0b729a: mov r12,#0xd1fa
0b729e  movbz r6,RL6
0b72a0  shl r6,#0x5
0b72a2  add r12,r6
0b72a4  mov r13,r12
0b72a6  add r13,#0x4
0b72a8  movb RL6,[r13]
0b72aa  movbz r6,RL6
0b72ac  mov 0xfd9c,r6
0b72b0  mov r6,0xe750
0b72b4  jmpr cc_EQ,0x0b72c4
0b72b6  mov r15,0x90d0
0b72ba  add r15,#0x10
0b72be  movb RL1,[r15]
0b72c0  jb r1.0x0,0x0b72e0
0b72c4  LAB_0b72c4: movb RL6,#0xdb
0b72c8  andb 0xc865,RL6
0b72cc  jnb 0xfd9c.0x1,0x0b735c
0b72d0  bclr 0xfd9c.0x1
0b72d2  bclr 0xfd9c.0x7
0b72d4  movb RL1,0xff1c
0b72d8  movb [r12+#0x6],RL1
0b72dc  bset 0xfd44.0x7
0b72de  jmpr cc_UC,0x0b7338
0b72e0  LAB_0b72e0: jb 0xfd9c.0x1,0x0b7316
0b72e4  mov r6,0x90d0
0b72e8  movb RL1,[r6+#0x3]
0b72ec  movb [r12+#0x6],RL1
0b72f0  mov r6,#0x5a
0b72f4  mov 0xfd9c,r6
0b72f8  bset 0xfd44.0x7
0b72fa  movb RL1,0x2cc
0b72fe  movb [r12+#0x9],RL1
0b7302  mov r14,r12
0b7304  add r14,#0x8
0b7308  movb RL1,[r14]
0b730a  cmpb RL1,#0xff
0b730e  jmpr cc_NC,0x0b7316
0b7310  movb RL1,[r14]
0b7312  addb RL1,#0x1
0b7314  movb [r14],RL1
0b7316  LAB_0b7316: movb RL6,[r15]
0b7318  jnb r6.0x1,0x0b731e
0b731c  bset 0xfd9c.0x7
0b731e  LAB_0b731e: movb RL6,#0x1
0b7320  movb [r12+#0x2],RL6
0b7324  mov r14,0x90d0
0b7328  movb RL1,[r14+#0x8]
0b732c  movb [r12+#0x3],RL1
0b7330  movb RL1,#0x24
0b7334  orb 0xc865,RL1
0b7338  LAB_0b7338: movb RL6,0xc865
0b733c  and r6,#0x25
0b7340  mov r12,0xfd9c
0b7344  and r12,#0xda
0b7348  or r12,r6
0b734a  mov r6,r12
0b734c  movb [r13],RL6
0b734e  jmpr cc_UC,0x0b735c
0b7350  LAB_0b7350: mov 0xfd9c,0xff1c
0b7354  movb RL6,#0xdb
0b7358  andb 0xc865,RL6
0b735c  LAB_0b735c: calls 0x0b79d4
0b7360  LAB_0b7360: mov r6,[r0+]
0b7362  rets
*/
