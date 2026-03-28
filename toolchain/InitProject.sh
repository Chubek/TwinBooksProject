NAME=$1

mkdir -p src/$1
mkdir -p include/$1

mkdir examples scripts tests

cp $ROOT/boilerplate/MIT_LICENSE LICENSE

touch $ROOT/INSTALL.md $ROOT/AGENTS.md $ROOT/README.md $ROOT/VERSION.md

touch $2.pc

mkdir doc && cd doc && doxygen -w

touch doc/GUIDE.md doc/ARCHITECTURE.md doc/FILES.md
