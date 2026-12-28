// crk_isr_tooth @ 09ddc0  (36 bytes)

/* Crank tooth interrupt. The hardware stores each tooth time by itself; this runs only after 18
   teeth, to start the ring 0xF758 from the front again. It copies the last two times (0xF778,
   0xF77A) to 0xF754 and 0xF756, just ahead of the ring, so that code reading one or two teeth back
   always finds them */

void crk_isr_tooth(void)

{
  DAT_00fcfe = 0xf758;
  v_tooth_stamp_prev = DAT_073778;
  DAT_00f756 = DAT_07377a;
  PECC7 = 0x212;
  return;
}


/* ---- disassembly ----
09ddc0  scxt 0xfe10,#0xf2c4
09ddc4  nop
09ddc6  mov r10,#0xf758
09ddca  mov 0xfcfe,r10
09ddce  mov r10,#0xf778
09ddd2  mov 0xf754,[r10]
09ddd6  add r10,#0x2
09ddd8  mov 0xf756,[r10]
09dddc  mov 0xfece,#0x212
09dde0  pop 0xfe10
09dde2  reti
*/
