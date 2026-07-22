import cv2
import numpy as np

aruco_dict = cv2.aruco.getPredefinedDictionary(cv2.aruco.DICT_4X4_50)
marker_img = np.zeros((300, 300), dtype=np.uint8)
cv2.aruco.generateImageMarker(aruco_dict, 0, 300, marker_img)
cv2.imwrite("marker_id0.png", marker_img)
