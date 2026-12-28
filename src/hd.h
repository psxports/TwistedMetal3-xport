#ifndef TM3_HD_H
#define TM3_HD_H

#include "frame.h"
#include "vid.h"

void hd_camera_cut(uint32 player);
void hd_cut_history(void);
void hd_page_begin(FRAME_PACKETS *packets);
sint32 hd_page_present(void);
void hd_preview_face(uint32 index, const MATRIX *matrix, const SVECTOR *vertices, const uint8 *indices, uint32 count);
void hd_ui_begin(FRAME_PACKETS *packets);
void hd_ui_end(void);
void hd_forget_object(const void *object);
void hd_reset(void);
void hd_snapshot(void);
sint32 hd_present(float phase);
void hd_free(void);
void hd_release_models(void);
void hd_release_terrain(void);

#endif
