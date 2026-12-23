# Downward optical-flow sensor (PMW3901 class), one reading.
# Rates are raw: they include the vehicle's own rotation. In body FLU axes the sensor reports
#   flow_x = v_x / d + w_y,   flow_y = v_y / d - w_x
# where v is the body velocity, d the distance to the surface along the camera axis and w the
# body angular rate. flow_ekf removes the rotation with the gyro.
std_msgs/Header header
float32 flow_x          # rad/s
float32 flow_y          # rad/s
uint8 quality           # 0 (no texture, do not use) .. 255
