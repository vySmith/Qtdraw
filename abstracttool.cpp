#include "abstracttool.h"
#include "vectordocument.h"

AbstractTool::AbstractTool(VectorDocument *document, QObject *parent)
    : QObject(parent), m_document(document)
{
}
