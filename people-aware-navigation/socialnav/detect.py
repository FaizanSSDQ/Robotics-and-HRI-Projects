"""Find people in a 2D LiDAR scan: points that are not on the map's walls, grouped
into leg-sized clusters, and legs close together merged into one person.

1. Background: drop end points within 10 cm of a wall in the (static) map.
2. Clusters: walk the scan in beam order; a gap of more than 12 cm starts a new cluster.
3. Legs: a cluster at most 30 cm wide.
4. People: legs closer than 45 cm are one person (centre between them). A single leg
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (81 of 90 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        mask[c] = True
    return people, mask
