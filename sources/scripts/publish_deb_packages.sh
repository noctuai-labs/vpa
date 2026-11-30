PACKAGES_DIRECTORY=../.packages
APT_REPOSITORY_URL="https://nexus.noctuai.com/repository/nct-apt-repository/"

for DEB_FILE in $PACKAGES_DIRECTORY/*
do
  DEB_FILE_REALPATH=`realpath $DEB_FILE`
  curl --fail -u $JENKINS_NEXUS_CREDS -X POST -H "Content-Type: multipart/form-data" --data-binary "@${DEB_FILE_REALPATH}" ${APT_REPOSITORY_URL}
done