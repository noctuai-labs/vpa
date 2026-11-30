# Stream issues

Things that were found, and can be tricky to debug:


## Some streams cannot connect

Try to install `/opt/nvidia/deepstream/deepstream/user_additional_install.sh` and based on this script try to figure out what resolved the issue.
Most likeley the stream has an audio channel - even if we does not read form it GStreamre still complain about it it did not find the correct codec.

You can still use `ffprobe <stream_uri>` to check the stream properties. Also there is an utility from ffmpeg, `ffplay <uri>` and you can also create a simple gst pipeline:

```bash
gst-launch-1.0 -e nvurisrcbin uri=<uri> ! queue ! m.sink_0 \
nvstreammux name=m width=1920 height=1080 batch-size=1 ! nvstreamtiler width=1920 height=1080 rows=1 columns=1 ! xvimagesink
```


## Stream connects, produces the buffers, but for every frame it sends the same picture.

Yup, it happend. Detected on old videos streamed by and rtsp server from file. 
I think it was due to encoding that was based on future frames too (need to double check on ffprobe if something like it happens again).
The solution was to install the additional deepstream packages.


# Why don't we install deepstream_additional_packages at first place.

Those packages are not installed by Nvidia's containers for a reason - they have bad licensing. Some of this pacakges are distributed under bad licenses. Here is the content from 6.3 image:
```bash
# additional components the user can self install
apt-get update
apt-get install -y gstreamer1.0-libav
apt-get install --reinstall -y gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-plugins-ugly libavresample-dev libavresample4 libavutil-dev libavutil56 libavcodec-dev libavcodec58 libavformat-dev libavformat58 libavfilter7 libde265-dev libde265-0 libx265-179 libx264-155 libvpx6 libmpeg2encpp-2.1-0 libmpeg2-4 libmpg123-0
```
Also as the documentation of the GStreamer says installing plugins-bad or plugins-ugly:

>  THE UGLY
> 
>   --- "When you have to shoot, shoot.  Don't talk."
> 
> There are times when the world needs a color between black and white.
> Quality code to match the good's, but two-timing, backstabbing and ready to
> sell your freedom down the river.  These plug-ins might have a patent noose
> around their neck, or a lock-up license, or any other problem that makes you
> think twice about shipping them.
> 
> We don't call them ugly because we like them less.  Does a mother love her
> son less because he's not as pretty as the other ones ? No  - she commends
> him on his great personality.  These plug-ins are the life of the party.
> And we'll still step in and set them straight if you report any unacceptable
> behaviour - because there are two kinds of people in the world, my friend:
> those with a rope around their neck and the people who do the cutting.
> 
>   THE BAD
> 
>   --- "That an accusation?"
> 
> No perfectly groomed moustache or any amount of fine clothing is going to
> cover up the truth - these plug-ins are Bad with a capital B. 
> They look fine on the outside, and might even appear to get the job done, but
> at the end of the day they're a black sheep. Without a golden-haired angel
> to watch over them, they'll probably land in an unmarked grave at the final
> showdown.
> 
> Don't bug us about their quality - exercise your Free Software rights,
> patch up the offender and send us the patch on the fastest steed you can
> steal from the Confederates. Because you see, in this world, there's two
> kinds of people, my friend: those with loaded guns and those who dig.
> You dig.