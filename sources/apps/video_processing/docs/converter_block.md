# Converter block

This block has a very simple job - it should convert the video stream to the format that would be suitable for the
downstream elements.

For now there is no reason, to use other elements that `nvvideoconvert`, also this element will automatically negotiate
caps of the output stream with next element in the pipeline.s
