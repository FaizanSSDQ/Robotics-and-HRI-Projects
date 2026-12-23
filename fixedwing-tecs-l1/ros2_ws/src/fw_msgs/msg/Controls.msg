# Control-surface and throttle commands. Positive deflections as in Beard and McLain:
# aileron + rolls left, elevator + pitches down, rudder + yaws left.
std_msgs/Header header
float64 aileron     # rad
float64 elevator    # rad
float64 rudder      # rad
float64 throttle    # 0..1
