FROM debian:sid
WORKDIR /project
RUN apt update && apt upgrade -y -q && apt install -y -q clang ninja-build git cmake gdb gcc libfmt-dev
CMD /bin/bash
