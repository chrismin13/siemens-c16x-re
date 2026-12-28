// eng_seg_task_17 @ 0d5d38  (14 bytes)

/* Task 0x17, once per ignition segment: calls misfire detection 0cab9e, the injector switch-off
   mask 0baece and the roughness blend 0a9e84 (misf_rough_blend_model, not a coolant heat model as
   the old note said; off in stock) */

void eng_seg_task_17(void)

{
  misf_seg_task();
  fuel_cyl_disable_mask();
  misf_rough_blend_model();
  return;
}


/* ---- disassembly ----
0d5d38  calls 0x0cab9e
0d5d3c  calls 0x0baece
0d5d40  calls 0x0a9e84
0d5d44  rets
*/
