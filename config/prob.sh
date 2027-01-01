# Competitive Programming helper: create a problem folder with template .cpp, in, out
# Usage: source /home/marcus06/CP/config/prob.sh  (add this line to ~/.bashrc or ~/.zshrc)

case ":${CPLUS_INCLUDE_PATH}:" in
    *":/home/marcus06/CP/templates/content:"*) ;;
    *) export CPLUS_INCLUDE_PATH="/home/marcus06/CP/templates/content:/home/marcus06/CP/templates/content/data-structure:/home/marcus06/CP/templates/content/math${CPLUS_INCLUDE_PATH:+:$CPLUS_INCLUDE_PATH}" ;;
esac

prob() {
    if [ -z "$1" ]; then
        echo "Usage: prob <NAME>"
        return 1
    fi

    local name="$1"
    local template="/home/marcus06/CP/templates/content/main_temp.cpp"

    mkdir -p "$name" || return 1

    if [ ! -f "$name/$name.cpp" ]; then
        if [ -f "$template" ]; then
            cp "$template" "$name/$name.cpp"
        else
            touch "$name/$name.cpp"
        fi
    fi

    touch "$name/in" "$name/out"
    cd "$name" || return 1
    echo "Ready: $(pwd)/$name.cpp"
}
