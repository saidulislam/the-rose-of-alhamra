// Sleeve heads along the moving deltoid, mm. Height and breadth are
// measured from the arm socket. Back sweep is a displacement at the
// exposed edge only, leaving the collar and inside armpit attached.
typedef struct {short height,radius,sweep;} CapCourse;
static const CapCourse shoulderCourses[8][14]={
 // Zayd. Three advancing rims, a high curved crest.
 {{-118,80,4},{-110,83,5},{-86,85,7},{-74,86,8},{-68,94,9},{-62,94,9},
  {-28,93,12},{-22,101,12},{-15,101,12},{14,98,10},{46,80,6},{65,60,4},{75,34,1},{81,0,0}},
 // Harith. Short stepped plates over a broad leather cap.
 {{-101,91,1},{-90,94,2},{-70,95,4},{-63,96,4},{-56,106,5},{-49,106,5},
  {-25,103,8},{-18,111,9},{-10,111,9},{15,107,7},{40,97,4},{56,73,2},{64,39,0},{69,0,0}},
 // Zahra. Light piping, a soft gathered roll behind the shoulder.
 {{-83,73,0},{-77,75,1},{-63,76,2},{-55,77,3},{-51,78,3},{-46,79,4},
  {-30,86,7},{-24,87,8},{-15,89,10},{12,91,14},{41,83,12},{59,67,9},{72,36,3},{76,0,0}},
 // Nadir. Long overlapping tongues with a backswept ridge.
 {{-126,76,5},{-119,80,7},{-85,81,10},{-78,82,12},{-72,88,13},{-66,88,14},
  {-35,90,17},{-29,95,18},{-23,95,19},{12,92,18},{37,87,12},{55,65,9},{66,36,4},{73,0,0}},
 // Safiya. Rounded gathered silk over an inset sleeve.
 {{-112,81,2},{-100,84,3},{-76,88,5},{-66,91,7},{-58,94,8},{-51,96,8},
  {-27,99,8},{-21,100,8},{-13,100,8},{8,97,8},{30,83,6},{47,62,4},{59,33,1},{66,0,0}},
 // Bashir. Broad, forward-flared shield plates, nearly flat on top.
 {{-139,93,-2},{-126,98,-4},{-92,100,-6},{-84,102,-7},{-75,114,-8},{-67,114,-8},
  {-30,110,-7},{-23,121,-7},{-12,121,-7},{19,116,-3},{49,106,0},{63,89,1},{71,54,1},{75,0,0}},
 // Khalid. Compact shoulder and a turned-back cuff.
 {{-72,68,2},{-66,70,3},{-55,71,4},{-51,72,5},{-47,79,5},{-43,79,5},
  {-23,77,8},{-18,84,9},{-13,84,9},{10,82,9},{34,73,8},{52,56,6},{62,29,3},{67,0,0}},
 // Zahir. Symmetric high crests with descending wide rims.
 {{-117,86,6},{-107,91,7},{-84,92,8},{-77,94,9},{-70,102,9},{-63,102,10},
  {-34,100,12},{-27,108,12},{-19,108,12},{21,105,10},{53,101,9},{72,83,6},{82,47,2},{88,0,0}}
};
