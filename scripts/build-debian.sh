#!/bin/bash
# FKLatex Debian Build Script
# Run this in a Debian/Ubuntu environment with Qt6 installed

set -e

VERSION="0.1.0-beta"
ARCH="amd64"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

echo "=== FKLatex Debian Package Builder ==="
echo "Version: $VERSION"
echo "Project directory: $PROJECT_DIR"

# Check for required tools
echo ""
echo "Checking dependencies..."
for cmd in cmake dpkg-deb; do
    if ! command -v $cmd &> /dev/null; then
        echo "Error: $cmd is required but not installed."
        exit 1
    fi
done

# Check for Qt6
if ! pkg-config --exists Qt6Core 2>/dev/null; then
    echo "Qt6 not found. Installing dependencies..."
    sudo apt-get update
    sudo apt-get install -y \
        build-essential \
        cmake \
        qt6-base-dev \
        qt6-tools-dev \
        qt6-tools-dev-tools \
        libgl1-mesa-dev \
        dpkg-dev
fi

cd "$PROJECT_DIR"

# Clean and create build directory
echo ""
echo "Configuring build..."
rm -rf build-deb
mkdir build-deb
cd build-deb

cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr

# Build
echo ""
echo "Building..."
cmake --build . --config Release -j$(nproc)

# Create Debian package structure
echo ""
echo "Creating Debian package structure..."
PKGDIR="$PROJECT_DIR/build-deb/debian-pkg"
rm -rf "$PKGDIR"
mkdir -p "$PKGDIR/DEBIAN"
mkdir -p "$PKGDIR/usr/bin"
mkdir -p "$PKGDIR/usr/share/applications"
mkdir -p "$PKGDIR/usr/share/icons/hicolor/256x256/apps"
mkdir -p "$PKGDIR/usr/share/doc/fklatex"

# Copy binary
cp fklatex "$PKGDIR/usr/bin/"
chmod +x "$PKGDIR/usr/bin/fklatex"

# Copy icon
cp "$PROJECT_DIR/logo.jpg" "$PKGDIR/usr/share/icons/hicolor/256x256/apps/fklatex.jpg"

# Copy documentation
cp "$PROJECT_DIR/README.md" "$PKGDIR/usr/share/doc/fklatex/"
cp "$PROJECT_DIR/LICENSE" "$PKGDIR/usr/share/doc/fklatex/"
cp "$PROJECT_DIR/NOTICE" "$PKGDIR/usr/share/doc/fklatex/"

# Create control file
cat > "$PKGDIR/DEBIAN/control" << EOF
Package: fklatex
Version: $VERSION
Section: editors
Priority: optional
Architecture: $ARCH
Depends: libqt6core6, libqt6gui6, libqt6widgets6, libqt6xml6, libqt6concurrent6
Maintainer: FKLatex Contributors
Homepage: https://github.com/jaisonlewis/FkLatex
Description: WYSIWYG LaTeX Page Layout Editor
 FKLatex (Frisky Koala LaTeX) is a visual page layout editor
 similar to QuarkXPress, Adobe InDesign, and Scribus - but
 designed specifically for generating LaTeX output.
EOF

# Create desktop entry
cat > "$PKGDIR/usr/share/applications/fklatex.desktop" << EOF
[Desktop Entry]
Name=FKLatex
Comment=WYSIWYG LaTeX Page Layout Editor
Exec=fklatex
Icon=fklatex
Terminal=false
Type=Application
Categories=Office;Publishing;Qt;
MimeType=application/x-fklatex;
EOF

# Build the package
echo ""
echo "Building .deb package..."
dpkg-deb --build "$PKGDIR"
mv "$PKGDIR.deb" "$PROJECT_DIR/FKLatex-$VERSION-$ARCH.deb"

echo ""
echo "=== Build Complete ==="
echo "Package: $PROJECT_DIR/FKLatex-$VERSION-$ARCH.deb"
echo ""
echo "To install: sudo dpkg -i FKLatex-$VERSION-$ARCH.deb"
echo "To fix dependencies: sudo apt-get install -f"
