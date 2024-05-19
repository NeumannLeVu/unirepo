package thedrake;

import java.io.PrintWriter;

public interface JSONSerializable {
    public void toJSON(PrintWriter writer);

    default String JSONString(String value) {
        return '"' + value + '"';
    }

    default String JSONKey2String(String value) {
        return JSONString(value) + ":";
    }

    default String JSONKeyValue(String key) {
        return JSONStringValue(key) + ':';
    }

    default String JSONStringValue(String value) {
        return '"' + value + '"';
    }

}
