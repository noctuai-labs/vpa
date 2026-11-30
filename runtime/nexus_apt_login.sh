echo "deb [trusted=yes] https://nexus.noctuai.com/repository/nct-apt-repository/ buster main" > /etc/apt/sources.list.d/noctuai-apt.list
{ \
  echo "machine nexus.noctuai.com"; \
  echo "login $1"; \
	echo "password $2"; \
} > /etc/apt/auth.conf.d/noctuai-internal.conf
{\
  echo "Package: *"; \
  echo "Pin: origin \"nexus.noctuai.com\""; \
  echo "Pin-Priority: 1001"; \
} > /etc/apt/preferences.d/noctuai-internal.pref
apt-get update