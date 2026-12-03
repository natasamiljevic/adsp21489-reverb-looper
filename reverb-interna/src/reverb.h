#ifndef REVERB_H_
#define REVERB_H_

#define MAX_COMBS 12
#define ACTIVE_COMBS 4

void reverb_reset(void);
void reverb_set_comb_count(int n);
float reverb_process(float input);

#endif
