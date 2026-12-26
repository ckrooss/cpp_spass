FROM debian:sid
WORKDIR /project
COPY packages.txt /tmp/devcontainer-packages.txt
RUN apt-get update && apt-get upgrade -y -q \
    && xargs apt-get install -y -q < /tmp/devcontainer-packages.txt
CMD ["/bin/bash"]
