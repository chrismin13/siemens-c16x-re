// obd_first_fail_log @ 0b1236  (134 bytes)

/* When cal 0xF225F!=0 and fault fail_cnt==0, logs up to 10 fault IDs & hit counts into 0xC7B8[10] /
   0xC3D8[10] (count 0xC3E2; called by 0ae28c) */

void obd_first_fail_log(short param_1)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  
  if (*(char *)((uint3)(*(short *)((uint3)(ushort)(param_1 * 10) + 0x9231c) + 3U & 0x3fff) + 0xf0000
               ) == '\0') {
    bVar5 = 10;
    cVar2 = DAT_00c3e2;
    if (cVar2 != '\0') {
      bVar4 = 0;
      while (bVar3 = DAT_00c3e2, bVar4 < bVar3) {
        if (param_1 == (&v_obd_first_fail_ids)[bVar4]) {
          uVar1 = bVar4 + 0xc3d8;
          if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != -1) {
            *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
                 *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
          }
          bVar3 = DAT_00c3e2;
          bVar5 = bVar4;
          bVar4 = bVar3;
        }
        else {
          bVar4 = bVar4 + 1;
        }
      }
    }
    if ((bVar5 == 10) && (bVar5 = DAT_00c3e2, bVar5 < 10)) {
      (&v_obd_first_fail_ids)[bVar5] = param_1;
      bVar5 = DAT_00c3e2;
      (&DAT_00c3d8)[bVar5] = 1;
      cVar2 = DAT_00c3e2;
      DAT_00c3e2 = cVar2 + '\x01';
    }
  }
  return;
}


/* ---- disassembly ----
0b1236  mov [-r0],r7
0b1238  mov [-r0],r6
0b123a  mov r4,r12
0b123c  shl r4,#0x2
0b123e  add r4,r12
0b1240  shl r4,#0x1
0b1242  mov r5,[r4+#0x631c]
0b1246  movb RL4,[r5+#0x3]
0b124a  cmpb RL4,#0x0
0b124c  jmpr cc_NE,0x0b12b6
0b124e  movb RL7,#0xa
0b1250  movb RL4,0xc3e2
0b1254  cmpb RL4,#0x0
0b1256  jmpr cc_ULE,0x0b1290
0b1258  movb RL6,#0x0
0b125a  jmpr cc_UC,0x0b128a
0b125c  LAB_0b125c: movbz r4,RL6
0b125e  shl r4,#0x1
0b1260  mov r5,[r4+#0xc7b8]
0b1264  cmp r12,r5
0b1266  jmpr cc_NE,0x0b1288
0b1268  mov r13,#0xc3d8
0b126c  movbz r4,RL6
0b126e  add r13,r4
0b1270  movb RL4,[r13]
0b1272  movbz r4,RL4
0b1274  cmp r4,#0xff
0b1278  jmpr cc_SGE,0x0b1280
0b127a  movb RL4,[r13]
0b127c  addb RL4,#0x1
0b127e  movb [r13],RL4
0b1280  LAB_0b1280: movb RL7,RL6
0b1282  movb RL6,0xc3e2
0b1286  jmpr cc_UC,0x0b128a
0b1288  LAB_0b1288: addb RL6,#0x1
0b128a  LAB_0b128a: cmpb RL6,0xc3e2
0b128e  jmpr cc_C,0x0b125c
0b1290  LAB_0b1290: cmpb RL7,#0xa
0b1294  jmpr cc_NE,0x0b12b6
0b1296  movb RL4,0xc3e2
0b129a  cmpb RL4,#0xa
0b129e  jmpr cc_NC,0x0b12b6
0b12a0  movbz r4,RL4
0b12a2  shl r4,#0x1
0b12a4  mov [r4+#0xc7b8],r12
0b12a8  movb RL4,#0x1
0b12aa  movbz r5,0xc3e2
0b12ae  movb [r5+#0xc3d8],RL4
0b12b2  subb 0xc3e2,0xff1e
0b12b6  LAB_0b12b6: mov r6,[r0+]
0b12b8  mov r7,[r0+]
0b12ba  rets
*/
