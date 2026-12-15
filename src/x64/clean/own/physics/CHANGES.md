# Where this code differs from the exe on purpose
- Two overlapping solids (hull, cylinder, brick against hull): the direction out is searched for from the three best of 26 starts. Of 3,000 made-up overlaps, checked by trying
  1,500 directions, ours was more than 3 cm beside the shortest way in 5 cases, the exe in 273; the exe also reported contacts of the wrong sign, or none.
- The same test moved the first body by 1 cm to the side to keep its search from failing. Ours does not need that.
- Brick against brick with more than four corners in the common area: a contact keeps four of them, which four depends on the order in which they are found. Ours is another order.
- A ball whose middle is inside a brick: pushed out through the nearest side, the exe took the side of the largest coordinate. Two balls at one place are pushed apart upwards instead of not at all.
- A line that starts inside a hull or cylinder: the normal is the direction of the line, the exe gave a normal without length.
- A listener hears the normal of the first point of a contact; the exe read it from the point with the number of the event.
- Broad phase: a box that moves far in one step makes no pairs that end again in the same step. The order of the pairs differs, so the last digits of a pile of bodies differ too.
- A body without mass or inertia stays at rest instead of getting endless speed. A cylinder along the front axis has a proper turn.
- The stop watches of the library are gone. The second solver of the library is left out: the game never chooses it.
- A terrain with one row or column, or with step 0, has no contacts; a hull without points has none. Slopes at the far edge of a terrain use its last cell.
- The engine has no threads and no tasks: a step took 0.3 ms of a frame of the battle in the profile. Contacts need no lock.
- A part that breaks off without a solid in its model gets a body without shape; the exe read past the end of the list. Without a world it gets no body.
