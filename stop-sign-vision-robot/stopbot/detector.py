"""YOLOv8 / YOLO11 exported to ONNX, run with ONNX Runtime; stop signs only.

The COCO-pretrained models already know the class "stop sign", so no training is needed
to start. Export once on a PC:  yolo export model=yolo11n.pt format=onnx imgsz=320
(the Ultralytics weights are AGPL-3.0 licensed and are not included in this repository).
"""
from dataclasses import dataclass
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (89 of 99 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        blob, r, pad = letterbox(rgb, self.size)
        out = self.sess.run(None, {self.inp: blob})[0]
        return decode(out, r, pad, self.conf, frame_wh=(rgb.shape[1], rgb.shape[0]))
