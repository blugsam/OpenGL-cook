FROM archlinux:latest

RUN pacman -Syu --noconfirm && \
    pacman -S --noconfirm \
      mingw-w64-gcc \
      mingw-w64-crt \
      mingw-w64-headers \
      mingw-w64-winpthreads \
      mingw-w64-binutils \
      ccache \
      cmake \
      ninja \
      make \
      pkgconf && \
    pacman -Scc --noconfirm

ENV CCACHE_DIR=/ccache
WORKDIR /work
