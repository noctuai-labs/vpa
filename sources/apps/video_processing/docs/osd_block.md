# OSD Block

This block is responsible for drawing the results on the screen (OSD stands for On Screen Display). This element is
optional in the pipeline. It was introduced to add to the pipeline some place where the Nvidia's OSD plugins
(which actually performs drawing the metadata on the screen).

This element may be treated as temporary, since the actual result drawing shouldn't be done on the device
(we need to send "clear" video stream for the CVMS, hence the result drawing should be done on the client side)