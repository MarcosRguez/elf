FROM gcc:16
RUN apt modernize-sources && apt update && apt full-upgrade -y --no-install-recommends && apt autoremove
RUN apt install -y cmake ninja-build gdb lldb clang-format llvm ccache
RUN apt install -y man-db manpages manpages-es locales sudo
RUN mkdir -p -m 0700 ~/.ssh && ssh-keyscan github.com >> ~/.ssh/known_hosts
# ENV LANG=es_ES.UTF-8 LANGUAGE=es_ES.UTF-8 LC_ALL=es_ES.UTF-8
RUN adduser vscode
RUN passwd -d vscode
RUN usermod -aG sudo vscode
USER vscode
RUN mkdir -p /home/vscode/.config/gdb/ && echo add-auto-load-safe-path /usr/local/lib64/libstdc++.so.6.0.35-gdb.py > /home/vscode/.config/gdb/gdbinit