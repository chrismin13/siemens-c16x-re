// obd_flt_trip_confirm @ 0c9860  (146 bytes)

/* increments 2-bit trip counter in status byte *R12 (or sets to 3 immediately if 1-trip flag 0x40
   set); calls obd_freeze_frame_capture (pending on trip 1, confirmed + MIL bits 0x0C on trip 3) */

void obd_flt_trip_confirm(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  byte bVar2;
  
  if ((*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) & 3) != 3) {
    if (((*(byte *)((uint3)(*(short *)((uint3)((param_3 & 0xff) << 3) + 0x90e90) + 0xf +
                            (param_2 & 0xff) & 0x3fff) + 0x70000) & 0x40) == 0) &&
       ((*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) & 8) == 0)) {
      *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0xfc |
           (*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) & 3) + 1;
    }
    else {
      *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0xfc | 3;
    }
    bVar2 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) & 3;
    if (bVar2 == 3) {
      *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) | 0xc;
      obd_freeze_frame_capture(param_3 & 0xff,0);
      uVar1 = ((param_3 & 0xff) >> 4) * 2 + 0xe1d0;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & ~(1 << (param_3 & 0xf));
    }
    else if (bVar2 == 1) {
      obd_freeze_frame_capture(param_3 & 0xff,1);
    }
  }
  return;
}


/* ---- disassembly ----
0c9860  mov [-r0],r6
0c9862  mov r6,r14
0c9864  movb RL1,[r12]
0c9866  and r1,#0x3
0c9868  cmp r1,#0x3
0c986a  jmpa cc_EQ,0x0c98ee
0c986e  movbz r14,RL6
0c9870  shl r14,#0x3
0c9872  mov r15,[r14+#0x8e90]
0c9876  add r15,#0xf
0c987a  mov r1,r13
0c987c  movbz r13,RL1
0c987e  add r15,r13
0c9880  movb RL1,[r15]
0c9882  jb r1.0x6,0x0c988c
0c9886  movb RL1,[r12]
0c9888  jnb r1.0x3,0x0c9898
0c988c  LAB_0c988c: movb RL1,[r12]
0c988e  andb RL1,#0xfc
0c9892  orb RL1,#0x3
0c9894  movb [r12],RL1
0c9896  jmpr cc_UC,0x0c98aa
0c9898  LAB_0c9898: movb RL1,[r12]
0c989a  andb RL1,#0xfc
0c989e  mov r2,r12
0c98a0  movb RL2,[r2]
0c98a2  andb RL2,#0x3
0c98a4  addb RL2,#0x1
0c98a6  orb RL1,RL2
0c98a8  movb [r12],RL1
0c98aa  LAB_0c98aa: movb RL1,[r12]
0c98ac  movbz r13,RL1
0c98ae  and r13,#0x3
0c98b0  cmp r13,#0x3
0c98b2  jmpr cc_EQ,0x0c98c2
0c98b4  cmp r13,#0x1
0c98b6  jmpr cc_NE,0x0c98ee
0c98b8  movbz r12,RL6
0c98ba  mov r13,#0x1
0c98bc  calla cc_UC,0x0c9408
0c98c0  jmpr cc_UC,0x0c98ee
0c98c2  LAB_0c98c2: movb RL1,[r12]
0c98c4  orb RL1,#0xc
0c98c8  movb [r12],RL1
0c98ca  movbz r12,RL6
0c98cc  mov r13,#0x0
0c98ce  calla cc_UC,0x0c9408
0c98d2  mov r12,#0xe1d0
0c98d6  movbz r1,RL6
0c98d8  shr r1,#0x4
0c98da  shl r1,#0x1
0c98dc  add r12,r1
0c98de  mov r13,[r12]
0c98e0  and r6,#0xf
0c98e4  mov r14,#0x1
0c98e6  shl r14,r6
0c98e8  cpl r14
0c98ea  and r13,r14
0c98ec  mov [r12],r13
0c98ee  LAB_0c98ee: mov r6,[r0+]
0c98f0  ret
*/
