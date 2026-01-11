#include "ProjectReader.h"
#include "../core/document/Document.h"
#include "../core/document/Page.h"
#include "../core/document/Layer.h"
#include "../core/frames/Frame.h"
#include "../core/frames/TextFrame.h"
#include "../core/frames/ImageFrame.h"
#include "../core/frames/ShapeFrame.h"
#include "../core/frames/ColumnFrame.h"
#include "../core/frames/BlockFrame.h"
#include "../core/text/TextModel.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

namespace fklatex {

Document* ProjectReader::read(const QString& filePath, QString* errorMessage) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMessage) {
            *errorMessage = QObject::tr("Failed to open file: %1").arg(filePath);
        }
        return nullptr;
    }

    return readFromData(file.readAll(), errorMessage);
}

Frame* ProjectReader::frameFromJson(const QJsonObject& obj, Document* doc) {
    Frame::Type type = static_cast<Frame::Type>(obj["type"].toInt());
    Frame* frame = nullptr;

    switch (type) {
        case Frame::Type::Text: {
            TextFrame* tf = new TextFrame();
            if (obj.contains("text") && tf->textModel()) {
                tf->textModel()->setPlainText(obj["text"].toString());
            }
            if (obj.contains("inset")) {
                QJsonObject inset = obj["inset"].toObject();
                Margins m;
                m.top = inset["top"].toDouble();
                m.bottom = inset["bottom"].toDouble();
                m.left = inset["left"].toDouble();
                m.right = inset["right"].toDouble();
                tf->setInset(m);
            }
            frame = tf;
            break;
        }
        case Frame::Type::Image: {
            ImageFrame* imgf = new ImageFrame();
            if (obj.contains("imagePath") && !obj["imagePath"].toString().isEmpty()) {
                imgf->loadImage(obj["imagePath"].toString());
            }
            if (obj.contains("fittingMode")) {
                imgf->setFitMode(static_cast<ImageFrame::FitMode>(obj["fittingMode"].toInt()));
            }
            frame = imgf;
            break;
        }
        case Frame::Type::Shape: {
            ShapeFrame::ShapeType shapeType = static_cast<ShapeFrame::ShapeType>(
                obj["shapeType"].toInt());
            ShapeFrame* sf = new ShapeFrame(shapeType);

            sf->setCornerRadius(obj["cornerRadius"].toDouble());
            sf->setPolygonSides(obj["polygonSides"].toInt(5));
            sf->setStarPolygon(obj["starPolygon"].toBool());
            sf->setStarInnerRadius(obj["starInnerRadius"].toDouble(0.5));

            // Stroke
            if (obj.contains("stroke")) {
                QJsonObject strokeObj = obj["stroke"].toObject();
                Stroke stroke;
                stroke.width = strokeObj["width"].toDouble(1);
                stroke.color = QColor(strokeObj["color"].toString("#ff000000"));
                stroke.style = static_cast<Qt::PenStyle>(strokeObj["style"].toInt(1));
                sf->setStroke(stroke);
            }

            // Fill
            if (obj.contains("fill")) {
                QJsonObject fillObj = obj["fill"].toObject();
                Fill fill;
                fill.type = static_cast<Fill::Type>(fillObj["type"].toInt(1));
                fill.color = QColor(fillObj["color"].toString("#ffffffff"));
                fill.gradientEndColor = QColor(fillObj["gradientEndColor"].toString("#ffffffff"));
                fill.gradientAngle = fillObj["gradientAngle"].toDouble(0);
                sf->setFill(fill);
            }

            // Line endpoints
            if (obj.contains("lineStart")) {
                QJsonObject ls = obj["lineStart"].toObject();
                sf->setLineStart(QPointF(ls["x"].toDouble(), ls["y"].toDouble()));
            }
            if (obj.contains("lineEnd")) {
                QJsonObject le = obj["lineEnd"].toObject();
                sf->setLineEnd(QPointF(le["x"].toDouble(), le["y"].toDouble()));
            }

            frame = sf;
            break;
        }
        case Frame::Type::Column: {
            ColumnFrame* cf = new ColumnFrame();
            cf->setColumnCount(obj["columnCount"].toInt(2));
            cf->setColumnSeparation(obj["columnSeparation"].toDouble(10));
            if (obj.contains("columnWidths")) {
                QList<double> widths;
                for (const QJsonValue& v : obj["columnWidths"].toArray()) {
                    widths.append(v.toDouble());
                }
                cf->setColumnWidths(widths);
            }
            frame = cf;
            break;
        }
        case Frame::Type::Block: {
            BlockFrame::BlockType blockType = static_cast<BlockFrame::BlockType>(
                obj["blockType"].toInt());
            BlockFrame* bf = new BlockFrame(blockType);
            bf->setTitle(obj["title"].toString());
            bf->setContent(obj["content"].toString());
            bf->setCornerRadius(obj["cornerRadius"].toDouble(5));
            if (obj.contains("titleBackgroundColor")) {
                bf->setTitleBackgroundColor(QColor(obj["titleBackgroundColor"].toString()));
            }
            if (obj.contains("contentBackgroundColor")) {
                bf->setContentBackgroundColor(QColor(obj["contentBackgroundColor"].toString()));
            }
            if (obj.contains("titleTextColor")) {
                bf->setTitleTextColor(QColor(obj["titleTextColor"].toString()));
            }
            if (obj.contains("contentTextColor")) {
                bf->setContentTextColor(QColor(obj["contentTextColor"].toString()));
            }
            frame = bf;
            break;
        }
        default:
            return nullptr;
    }

    if (frame) {
        // Common properties
        if (obj.contains("geometry")) {
            QJsonObject geom = obj["geometry"].toObject();
            frame->setGeometry(QRectF(
                geom["x"].toDouble(),
                geom["y"].toDouble(),
                geom["width"].toDouble(),
                geom["height"].toDouble()
            ));
        }
        frame->setRotation(obj["rotation"].toDouble());
        frame->setLocked(obj["locked"].toBool());
        frame->setVisible(obj["visible"].toBool(true));

        // Set layer if available
        if (doc && doc->activeLayer()) {
            frame->setLayer(doc->activeLayer());
        }
    }

    return frame;
}

Document* ProjectReader::readFromData(const QByteArray& data, QString* errorMessage) {
    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(data, &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        if (errorMessage) {
            *errorMessage = QObject::tr("JSON parse error: %1").arg(parseError.errorString());
        }
        return nullptr;
    }

    QJsonObject root = jsonDoc.object();

    // Check version
    if (!root.contains("fklatex")) {
        if (errorMessage) {
            *errorMessage = QObject::tr("Not a valid FKLatex file");
        }
        return nullptr;
    }

    QJsonObject docObj = root["document"].toObject();

    // Create document
    Document* doc = new Document();

    // Settings
    if (docObj.contains("settings")) {
        QJsonObject settingsObj = docObj["settings"].toObject();
        DocumentSettings settings = doc->settings();

        if (settingsObj.contains("pageSize")) {
            QJsonObject ps = settingsObj["pageSize"].toObject();
            settings.pageSize = QSizeF(ps["width"].toDouble(), ps["height"].toDouble());
        }

        if (settingsObj.contains("margins")) {
            QJsonObject m = settingsObj["margins"].toObject();
            settings.margins.top = m["top"].toDouble();
            settings.margins.bottom = m["bottom"].toDouble();
            settings.margins.left = m["left"].toDouble();
            settings.margins.right = m["right"].toDouble();
        }

        if (settingsObj.contains("documentClass")) {
            settings.documentClass = settingsObj["documentClass"].toString();
        }

        doc->setSettings(settings);
    }

    // Layers
    if (docObj.contains("layers")) {
        // Clear default layer first if we have custom layers
        QJsonArray layersArray = docObj["layers"].toArray();
        if (!layersArray.isEmpty()) {
            // Remove default layers
            while (doc->layerCount() > 0) {
                doc->removeLayer(0);
            }

            for (const QJsonValue& val : layersArray) {
                QJsonObject layerObj = val.toObject();
                Layer* layer = doc->addLayer(layerObj["name"].toString());
                layer->setVisible(layerObj["visible"].toBool(true));
                layer->setLocked(layerObj["locked"].toBool(false));
                if (layerObj.contains("color")) {
                    layer->setColor(QColor(layerObj["color"].toString()));
                }
            }
        }
    }

    // Pages
    if (docObj.contains("pages")) {
        // Remove default page
        while (doc->pageCount() > 0) {
            doc->removePage(0);
        }

        QJsonArray pagesArray = docObj["pages"].toArray();
        for (const QJsonValue& val : pagesArray) {
            QJsonObject pageObj = val.toObject();
            Page* page = doc->addPage();

            if (pageObj.contains("pageSize")) {
                QJsonObject ps = pageObj["pageSize"].toObject();
                page->setPageSizeOverride(QSizeF(ps["width"].toDouble(), ps["height"].toDouble()));
            }

            // Frames
            if (pageObj.contains("frames")) {
                QJsonArray framesArray = pageObj["frames"].toArray();
                for (const QJsonValue& frameVal : framesArray) {
                    Frame* frame = frameFromJson(frameVal.toObject(), doc);
                    if (frame) {
                        page->addFrame(frame);
                    }
                }
            }
        }
    }

    // Document tracks modification via timestamps, so newly loaded is considered "clean"
    return doc;
}

} // namespace fklatex
